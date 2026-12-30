#include "ble.h"
#include "settings.h"
#include "system_log.h"
#include "central.h"
#include "hids.h"
#include "esp_log.h"
#include "esp_random.h"
#include "esp_hosted.h"
#include "bsp/m5stack_tab5.h"
#include "freertos/task.h"
#include "nvs.h"
#include "nvs_flash.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"
#include "host/ble_gap.h"
#include "host/ble_store.h"
#include "host/ble_sm.h"
#include "host/util/util.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"
#include "os/os_mbuf.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "nimble/nimble_npl.h"
#include <stdio.h>
#include <limits.h>
#include <string.h>

typedef struct { bool valid,connected,ready; ble_addr_t addr; uint16_t conn;
                 unsigned subscribed; uint32_t retry;
                 bool secured, closing, paused, refresh_requested; uint32_t close_retry;
                 unsigned tx[2], fail[2], disconnects, retry_streak; uint32_t connected_at; int last_reason; uint16_t interval; } peer_t;
/* Slots 0/1 are central inputs, 2/3 are peripheral destinations. */
static peer_t peer[4];
static ble_addr_t candidates[SCAN_MAX];
static uint32_t scan_id, last_publish;
static bool scan_requested, input_queued, input_paused;
static unsigned reconnect_cursor;
static int queued_slot=-1;
static ble_addr_t queued_addr;
/* Each destination owns its own bounded queues. Relative movement is retained
   until NimBLE accepts it. Button transitions remain ordered. */
#define TX_DEPTH 24
typedef struct { uint8_t data[8]; int32_t x,y,w; } tx_item_t;
typedef struct {
    tx_item_t items[TX_DEPTH]; unsigned head,count,streak,overflow;
    uint32_t retry;
} tx_queue_t;
static tx_queue_t txq[2][2];
static void clear_tx(int i) {
    if(i>=2 && i<4) memset(txq[i-2],0,sizeof txq[i-2]);
}
static switch_state_t state;
static router_t router;
static QueueHandle_t commands,snapshots,local;
typedef struct { output_kind_t kind; uint8_t data[8]; size_t len; } local_t;
static struct ble_npl_callout tick;
static nvs_handle_t nv;
static bool nv_ok, synced;
static int pairing_slot=-1, output_slot=-1, passkey_conn=-1, connecting=-1, provisional=-1;
static unsigned provisional_subs;
static uint32_t provisional_deadline;
static uint32_t pair_deadline, sync_deadline, adv_retry, central_resume, connect_deadline, queued_retry, radio_quiet, next_tx;
static unsigned adv_failures, adv_delay=250;
static int adv_result=INT_MIN;
static bool sync_waiting, transport_ok;
static int controller_init_result=INT_MIN, controller_enable_result=INT_MIN, nimble_result=INT_MIN, scan_result=INT_MIN;
static unsigned scan_reports, hid_reports, host_resets;
static uint8_t own_addr;
static const char *slot_name[]={"Keyboard","Mouse","Surface","Phone"};
static unsigned last_active, peak_active;
typedef struct { bool used, terminating; uint16_t handle; uint32_t retry; } rejected_t;
static rejected_t rejected[8];
static int capacity_links=-1;
static uint32_t ms(void) { return (uint32_t)(xTaskGetTickCount()*portTICK_PERIOD_MS); }
static bool expired(uint32_t deadline) { return !deadline || (int32_t)(ms()-deadline)>=0; }
static unsigned closing_rejected(void) {
    unsigned n=0; for(unsigned j=0;j<8;j++) n+=rejected[j].used;
    return n;
}
static void reject_link(uint16_t handle) {
    for(unsigned j=0;j<8;j++) {
        if(rejected[j].used && rejected[j].handle==handle) return;
        if(!rejected[j].used) {
            rejected[j]=(rejected_t){.used=true,.handle=handle};
            int rc=ble_gap_terminate(handle,BLE_ERR_REM_USER_CONN_TERM);
            rejected[j].terminating=rc==0; rejected[j].retry=ms()+1000;
            system_log_add("INFO","GAP","Rejecting link %u; terminate rc=%d",handle,rc);
            return;
        }
    }
    ble_gap_terminate(handle,BLE_ERR_REM_USER_CONN_TERM);
    system_log_add("WARN","GAP","Rejected link tracking full");
}
static void reap_rejected(void) {
    for(unsigned j=0;j<8;j++) if(rejected[j].used && expired(rejected[j].retry)) {
        struct ble_gap_conn_desc d;
        if(ble_gap_conn_find(rejected[j].handle,&d)) { rejected[j].used=false; continue; }
        if(!rejected[j].terminating) {
            int rc=ble_gap_terminate(rejected[j].handle,BLE_ERR_REM_USER_CONN_TERM);
            rejected[j].terminating=rc==0;
        }
        rejected[j].retry=ms()+1000;
    }
}
static void status(const char *s) {
    if(strcmp(state.status,s)) { ESP_LOGI("control_ble","%s",s); system_log_add("INFO","BLE","%s",s); }
    snprintf(state.status,sizeof state.status,"%s",s);
}
static int by_conn(uint16_t c) {
    for(int i=0;i<4;i++) if(peer[i].connected && peer[i].conn==c) return i;
    return -1;
}
static int by_addr(const ble_addr_t *a,int first,int end) {
    for(int i=first;i<end;i++) if(peer[i].valid && !ble_addr_cmp(a,&peer[i].addr)) return i;
    return -1;
}
static void save_peer(int i,const ble_addr_t *a) {
    peer[i].valid=true; peer[i].addr=*a;
    if(nv_ok) { char key[8]; snprintf(key,sizeof key,"peer%d",i);
        if(nvs_set_blob(nv,key,a,sizeof *a)==ESP_OK) nvs_commit(nv); }
}
static const char *code_str(int code,char *buf,size_t len) {
    if(code==INT_MIN) return "--";
    if(code==0) return "OK";
    snprintf(buf,len,"0x%08x",(unsigned)code); return buf;
}
static void publish(void) {
    state.paused=state.reconnecting=0;
    for(int i=0;i<4;i++) { if(peer[i].paused) state.paused|=1u<<i; if(peer[i].refresh_requested || connecting==i || (input_queued && queued_slot==i)) state.reconnecting|=1u<<i; }
    input_paused=peer[0].paused && peer[1].paused;
    char a[12],b[12],c[12],d[12];
    snprintf(state.diagnostic,sizeof state.diagnostic,
        "SDIO %s | Init %s | Enable %s\nNimBLE %s | HCI %s | Resets %u\nScan %s | RX %u | HID %u | List %u\nAdvertising %s | rc %d | failures %u\nCapacity last links %d | closing %u",
        transport_ok?"OK":"--",code_str(controller_init_result,a,sizeof a),
        code_str(controller_enable_result,b,sizeof b),code_str(nimble_result,c,sizeof c),
        synced?"OK":sync_waiting?"WAIT":"--",host_resets,
        code_str(scan_result,d,sizeof d),scan_reports,hid_reports,state.scan_count,
        synced && ble_gap_adv_active()?"ON":"OFF",adv_result,adv_failures,capacity_links,closing_rejected());
    state.active_links=state.linked=0;
    for(int i=0;i<4;i++) if(peer[i].connected) { state.active_links++; state.linked|=1u<<i; }
    if(state.active_links>peak_active) peak_active=state.active_links;
    if(state.active_links!=last_active) { system_log_add("INFO","Links","Active links %u / 4 (peak %u)",state.active_links,peak_active); last_active=state.active_links; }
    size_t pos=0; state.links[0]=0;
    for(int i=0;i<4;i++) {
        peer_t *p=&peer[i];
        int n=snprintf(state.links+pos,sizeof state.links-pos,"%s: %s | handle %u | interval %u.%02u ms\n%s | K %s M %s | TX %u/%u | errors %u/%u\nDisconnects %u | last 0x%x\n",slot_name[i],p->paused?"PAUSED":p->connected?"LINKED":"offline",p->connected?p->conn:0,p->connected?(unsigned)p->interval*5/4:0,p->connected?((unsigned)p->interval*25)%100:0,p->secured?"Encrypted":"Not secured",p->subscribed&1?"on":"off",p->subscribed&2?"on":"off",p->tx[0],p->tx[1],p->fail[0],p->fail[1],p->disconnects,(unsigned)p->last_reason);
        if(n<0 || (size_t)n>=sizeof state.links-pos) break;
        pos+=(size_t)n;
        if(i>=2) {
            tx_queue_t *k=&txq[i-2][OUT_KEYBOARD], *m=&txq[i-2][OUT_MOUSE];
            n=snprintf(state.links+pos,sizeof state.links-pos,"Queue K/M %u/%u | overflow %u/%u\n",k->count,m->count,k->overflow,m->overflow);
            if(n<0 || (size_t)n>=sizeof state.links-pos) break;
            pos+=(size_t)n;
        }
    }
    state.keyboard_ready=router.channels[0]; state.mouse_ready=router.channels[1];
    state.selected=router.selected; state.ready=router.ready; state.ble_ready=synced;
    state.saved=0; for(int i=0;i<4;i++) if(peer[i].valid) state.saved|=1u<<i;
    state.input_connected=(peer[0].ready?1:0)|(peer[1].ready?2:0);
    state.output_connected=(peer[2].ready?1:0)|(peer[3].ready?2:0);
    state.pairing=pairing_slot>=0 || output_slot>=0 || provisional>=0; state.scan_pending=scan_requested; state.input_paused=input_paused;
    xQueueOverwrite(snapshots,&state);
}
static void update_ready(void) {
    unsigned keys=1,mouse=1;
    for(int i=2;i<4;i++) {
        peer_t *p=&peer[i];
        p->ready=p->connected && p->secured && p->valid && !p->closing && !p->paused && p->subscribed!=0;
        if(p->ready && (p->subscribed&1)) keys|=1u<<(i-1);
        if(p->ready && (p->subscribed&2)) mouse|=1u<<(i-1);
    }
    router_channels(&router,keys,mouse); publish();
}
/* A bonded host may arrive with a private address before its identity is
   resolved. Keep it isolated from routing until the encrypted identity matches
   a saved destination. Only one such connection is allowed at a time. */
static bool bind_provisional(uint16_t handle, const struct ble_gap_conn_desc *d) {
    if(provisional!=(int)handle || !d->sec_state.encrypted || !d->sec_state.bonded) return false;
    int i=by_addr(&d->peer_id_addr,2,4);
    if(i<2 || peer[i].connected || peer[i].closing || peer[i].paused) return false;
    clear_tx(i);
    peer[i].connected=true; peer[i].ready=false; peer[i].secured=true; peer[i].closing=false;
    peer[i].conn=handle; peer[i].connected_at=ms(); peer[i].interval=d->conn_itvl;
    peer[i].subscribed=provisional_subs;
    provisional=-1; provisional_subs=0;
    system_log_add("INFO","GAP","Bonded %s identity resolved; link=%u",slot_name[i],handle);
    status("Bonded destination reconnected"); update_ready(); return true;
}
static void end_provisional(const char *reason) {
    if(provisional<0) return;
    uint16_t handle=(uint16_t)provisional; provisional=-1; provisional_subs=0;
    system_log_add("WARN","GAP","Unresolved link %u: %s",handle,reason);
    reject_link(handle);
}
static int32_t bounded_add(int32_t a,int32_t v) {
    int32_t n=a+v; return n>4096?4096:n< -4096?-4096:n;
}
static int8_t take_delta(int32_t v) { return v>127?127:v< -127?-127:(int8_t)v; }
static void enqueue(int i,output_kind_t k,const uint8_t *data,size_t n) {
    peer_t *p=&peer[i];
    if(!p->connected || !p->secured || !p->valid || p->closing || p->paused || !(p->subscribed&(1u<<k))) return;
    tx_queue_t *q=&txq[i-2][k];
    if(k==OUT_MOUSE && q->count) {
        tx_item_t *tail=&q->items[(q->head+q->count-1)%TX_DEPTH];
        if(tail->data[0]==data[0]) {
            tail->x=bounded_add(tail->x,(int8_t)data[1]);
            tail->y=bounded_add(tail->y,(int8_t)data[2]);
            tail->w=bounded_add(tail->w,(int8_t)data[3]);
            return;
        }
    }
    if(q->count==TX_DEPTH) {
        /* A neutral report followed by the latest state prevents stuck keys
           or buttons if a stalled host exhausts the queue. */
        q->head=q->count=0; q->overflow++;
        memset(&q->items[0],0,sizeof q->items[0]); q->count=1;
    }
    tx_item_t *v=&q->items[(q->head+q->count)%TX_DEPTH];
    memset(v,0,sizeof *v);
    if(k==OUT_MOUSE) {
        v->data[0]=data[0]; v->x=(int8_t)data[1]; v->y=(int8_t)data[2]; v->w=(int8_t)data[3];
    } else memcpy(v->data,data,n);
    q->count++;
}
static void flush_tx(int i,output_kind_t k) {
    tx_queue_t *q=&txq[i-2][k]; peer_t *p=&peer[i];
    if(!q->count || !expired(q->retry)) return;
    if(!p->connected || !p->secured || !p->valid || p->closing || p->paused || !(p->subscribed&(1u<<k))) {
        memset(q,0,sizeof *q); return;
    }
    tx_item_t *v=&q->items[q->head];
    uint8_t report[8]; memcpy(report,v->data,sizeof report);
    int8_t x=0,y=0,w=0;
    if(k==OUT_MOUSE) {
        x=take_delta(v->x); y=take_delta(v->y); w=take_delta(v->w);
        report[1]=(uint8_t)x; report[2]=(uint8_t)y; report[3]=(uint8_t)w;
    }
    int rc=hids_send(p->conn,k,report,k==OUT_KEYBOARD?8:4);
    if(rc) {
        unsigned fails=++p->fail[k];
        if(fails==1 || (fails&255)==0) system_log_add("WARN","HID","%s %s notify rc=%d errors=%u",slot_name[i],k==OUT_KEYBOARD?"keyboard":"mouse",rc,fails);
        if(q->streak<4) q->streak++;
        q->retry=ms()+(10u<<q->streak);
        return;
    }
    p->tx[k]++; q->streak=0; q->retry=0;
    v->x-=x; v->y-=y; v->w-=w;
    if(k==OUT_KEYBOARD || (!v->x && !v->y && !v->w)) {
        q->head=(q->head+1)%TX_DEPTH; q->count--;
    }
}
static void emit(void *ctx,unsigned d,output_kind_t k,const uint8_t *p,size_t n) {
    (void)ctx;
    if(d==0) {
        local_t e={.kind=k,.len=n}; memcpy(e.data,p,n);
        if(xQueueSend(local,&e,0)!=pdTRUE) { /* Local UI is best effort. */ }
    } else if(d<=2) enqueue(d+1,k,p,n);
}
static void input(uint16_t conn,const hid_event_t *e) {
    int i=by_conn(conn); if(i>=0 && i<2 && peer[i].ready) router_input(&router,e);
}
static void central_result(uint16_t c,bool ready) {
    int i=by_conn(c); if(i<0 || i>1) return;
    if(peer[i].closing) return;
    peer[i].ready=ready;
    if(!ready) { status("HID discovery failed"); ble_gap_terminate(c,BLE_ERR_REM_USER_CONN_TERM); }
    else {
        peer[i].refresh_requested=false; peer[i].retry_streak=0;
        if(!peer[i].valid) save_peer(i,&peer[i].addr);
        if(pairing_slot==i) pairing_slot=-1;
        status(i==0?"Keyboard ready":"Mouse ready");
    }
    publish();
}
static void advertise(void);
static void set_paused(int i,bool paused);
static int gap_event(struct ble_gap_event *e,void *arg);
/* Serialize radio procedures on the host task. */
static bool stop_advertising(void) {
    if(!ble_gap_adv_active()) return true;
    int rc=ble_gap_adv_stop();
    if(rc && rc!=BLE_HS_EALREADY) {
        system_log_add("WARN","GAP","Advertising stop rc=%d",rc);
        return false;
    }
    return true;
}
static uint32_t input_backoff(unsigned streak) {
    if(streak>4) streak=4;
    return (options[OPT_RETRY_SEC]*1000u) << streak;
}
static void scan_stop(void) {
    scan_requested=false;
    if(!state.scanning) { status("Scan stopped"); return; }
    int rc=ble_gap_disc_cancel(); scan_result=rc;
    if(!rc || rc==BLE_HS_EALREADY) {
        state.scanning=false; central_resume=ms()+15000;
        status("Scan stopped; select a device");
    } else {
        state.scanning=ble_gap_disc_active();
        status("Scan stop failed; try again");
        system_log_add("WARN","GAP","Scan cancel rc=%d",rc);
    }
    publish();
}
static void scan_start(void) {
    if(!synced || pairing_slot>=0 || output_slot>=0 || provisional>=0) { status("Pairing or radio busy"); return; }
    if(state.scanning) return;
    if(input_queued && pairing_slot<0) { input_queued=false; queued_slot=-1; }
    if(connecting>=0) {
        scan_requested=true;
        int rc=ble_gap_conn_cancel();
        if(rc && rc!=BLE_HS_EALREADY) {
            scan_requested=false; status("Connection cancellation failed");
            system_log_add("WARN","GAP","Connect cancel rc=%d",rc);
        } else status("Waiting for connection cancellation");
        publish(); return;
    }
    scan_requested=false;
    if(!stop_advertising()) { status("Radio busy; scan not started"); publish(); return; }
    struct ble_gap_disc_params p={0}; p.passive=0; p.filter_duplicates=1;
    state.scan_count=0; scan_reports=hid_reports=0;
    memset(state.scan,0,sizeof state.scan); memset(candidates,0,sizeof candidates);
    int rc=ble_gap_disc(own_addr,options[OPT_SCAN_SEC]*1000,&p,gap_event,NULL);
    scan_result=rc; ESP_LOGI("control_ble","Scan start rc=%d",rc);
    state.scanning=rc==0; status(rc?"Scan could not start":"Scanning for input devices"); publish();
}
static void connect_input(int i,const ble_addr_t *a) {
    if(!synced || i<0 || i>1 || peer[i].paused || peer[i].connected || connecting>=0) return;
    if(!expired(radio_quiet)) { queued_slot=i; queued_addr=*a; input_queued=true; queued_retry=radio_quiet; return; }
    if(ble_gap_adv_active()) {
        if(stop_advertising()) { queued_slot=i; queued_addr=*a; input_queued=true; queued_retry=ms()+300; radio_quiet=queued_retry; return; }
    }
    if(state.scanning) { ble_gap_disc_cancel(); state.scanning=false; }
    if(!stop_advertising()) {
        peer[i].retry=ms()+10000;
        if(pairing_slot==i) pairing_slot=-1;
        status("Radio busy; input not connected"); return;
    }
    struct ble_gap_conn_params p={0};
    p.scan_itvl=0x0060; p.scan_window=0x0030;
    p.itvl_min=options[OPT_CONN_MS]*4/5; p.itvl_max=p.itvl_min+16;
    p.supervision_timeout=600;
    int rc=ble_gap_connect(own_addr,a,15000,&p,gap_event,(void *)(intptr_t)(i+1));
    if(rc) {
        system_log_add("WARN","GAP","%s connect request rc=%d",slot_name[i],rc);
        peer[i].retry=ms()+input_backoff(++peer[i].retry_streak);
        if(pairing_slot==i && !expired(pair_deadline)) {
            queued_slot=i; queued_addr=*a; input_queued=true; queued_retry=ms()+1500;
            radio_quiet=queued_retry; status("Input pairing retry scheduled");
        } else { char msg[64]; snprintf(msg,sizeof msg,"Input connect rc=%d",rc); status(msg); }
    }
    else { connecting=i; connect_deadline=ms()+20000; status("Connecting to input"); }
}
static void advertise(void) {
    if(!synced || connecting>=0 || input_queued || pairing_slot>=0 || provisional>=0 || state.scanning || closing_rejected() || ble_gap_adv_active() || !expired(adv_retry) || !expired(radio_quiet)) return;
    bool space=output_slot>=0 && !peer[output_slot].paused;
    for(int i=2;i<4;i++) space |= peer[i].valid && !peer[i].paused && !peer[i].connected && !peer[i].closing;
    if(!space) return;
    unsigned active=0; for(int i=0;i<4;i++) active+=peer[i].connected;
    if(active>=4) return;
    struct ble_hs_adv_fields f={0};
    f.flags=BLE_HS_ADV_F_DISC_GEN|BLE_HS_ADV_F_BREDR_UNSUP;
    f.name=(const uint8_t *)"Control Tab5"; f.name_len=12; f.name_is_complete=1;
    f.uuids16=(ble_uuid16_t[]){BLE_UUID16_INIT(0x1812)}; f.num_uuids16=1; f.uuids16_is_complete=1;
    const char *stage="fields";
    int rc=ble_gap_adv_set_fields(&f);
    if(rc) goto failed;
    struct ble_gap_adv_params p={0}; p.conn_mode=BLE_GAP_CONN_MODE_UND; p.disc_mode=BLE_GAP_DISC_MODE_GEN;
    p.itvl_min=options[OPT_ADV_MS]*8/5; p.itvl_max=p.itvl_min+32;
    /* Resume connectable advertising after each connection while a slot is free.
       New hosts must still be enrolled explicitly from Devices. */
    stage="start";
    rc=ble_gap_adv_start(own_addr,NULL,BLE_HS_FOREVER,&p,gap_event,NULL);
    if(rc) goto failed;
    adv_result=0; adv_delay=250; adv_retry=0; capacity_links=-1;
    system_log_add("INFO","GAP","Destination advertising started");
    return;
failed:
    adv_result=rc; adv_failures++;
    unsigned delay=adv_delay;
    if(rc==BLE_HS_HCI_ERR(7)) {
        capacity_links=(int)active;
        if(delay<30000) delay=30000;
    }
    adv_retry=ms()+delay;
    adv_delay=delay<8000?delay*2:8000;
    if(adv_delay<=4000 && delay<=2000) central_resume=ms()+5000;
    system_log_add("WARN","GAP","Advertising %s rc=%d links=%u; retry in %u ms",stage,rc,active,delay);
    char msg[64];
    if(rc==BLE_HS_HCI_ERR(7)) {
        snprintf(msg,sizeof msg,"Radio capacity at %u links; pause a device",active);
        /* A new, explicitly requested destination gets one input slot if the
           controller refuses advertising. Keep the bond and show the pause. */
        if(output_slot>=0) {
            int relief=peer[1].connected && !peer[1].paused?1:peer[0].connected && !peer[0].paused?0:-1;
            if(relief>=0) { set_paused(relief,true); adv_retry=ms()+1500; snprintf(msg,sizeof msg,"%s paused to free radio for pairing",slot_name[relief]); }
        }
    }
    else snprintf(msg,sizeof msg,"Advertising rc=%d; retrying",rc);
    status(msg);
}
static void forget(int i) {
    if(i<0 || i>=4) return;
    if(connecting==i) ble_gap_conn_cancel();
    if(peer[i].connected) { peer[i].ready=false; peer[i].closing=true; update_ready(); ble_gap_terminate(peer[i].conn,BLE_ERR_REM_USER_CONN_TERM); }
    if(peer[i].valid) ble_store_util_delete_peer(&peer[i].addr);
    peer[i].valid=false; peer[i].paused=false; peer[i].refresh_requested=false; peer[i].retry_streak=0;
    if(nv_ok) { char key[8]; snprintf(key,sizeof key,"peer%d",i); nvs_erase_key(nv,key); nvs_commit(nv); }
    system_log_add("INFO","Settings","Forgot %s",slot_name[i]); status("Peer forgotten");
}
static void cancel_pairing(void) {
    input_queued=false; queued_slot=-1; scan_requested=false;
    if(provisional>=0) end_provisional("cancelled");
    if(connecting>=0 && pairing_slot==connecting) ble_gap_conn_cancel();
    for(int i=0;i<4;i++) if(peer[i].connected && !peer[i].valid)
        ble_gap_terminate(peer[i].conn,BLE_ERR_REM_USER_CONN_TERM);
    pairing_slot=output_slot=-1;
    state.passkey_pending=state.confirm_pending=state.display_passkey=false;
    passkey_conn=-1;
    if(ble_gap_adv_active()) ble_gap_adv_stop();
}
static void select_routes(unsigned mask) {
    mask &= ROUTE_ALL; if(!mask) mask=1;
    for(int i=2;i<4;i++) if((router.selected & (1u<<(i-1))) && !(mask & (1u<<(i-1)))) clear_tx(i);
    router_select(&router,mask); settings_save_route(mask);
}
static void close_peer(int i) {
    peer_t *p=&peer[i];
    if(!p->connected || p->closing) return;
    /* Best-effort releases before closing the physical link. */
    if(i>=2 && p->secured) {
        const uint8_t zero[8]={0};
        if(p->subscribed&1) hids_send(p->conn,OUT_KEYBOARD,zero,8);
        if(p->subscribed&2) hids_send(p->conn,OUT_MOUSE,zero,4);
    }
    p->ready=false; p->closing=true;
    if(i<2) {
        for(int d=0;d<2;d++) memset(&txq[d][i],0,sizeof txq[d][i]);
        router_reset_kind(&router,i==0?OUT_KEYBOARD:OUT_MOUSE);
    } else clear_tx(i);
    int rc=ble_gap_terminate(p->conn,BLE_ERR_REM_USER_CONN_TERM);
    p->close_retry=ms()+2000;
    system_log_add("INFO","GAP","%s close rc=%d",slot_name[i],rc);
    update_ready();
}
static void set_paused(int i,bool paused) {
    if(i<0 || i>=4) return;
    peer_t *p=&peer[i]; p->paused=paused;
    if(paused) {
        p->refresh_requested=false;
        if(pairing_slot==i || output_slot==i) cancel_pairing();
        if(queued_slot==i) { input_queued=false; queued_slot=-1; }
        if(connecting==i) ble_gap_conn_cancel();
        if(i>=2 && provisional>=0) end_provisional("destination pause");
        close_peer(i);
        if(i>=2 && ble_gap_adv_active()) stop_advertising();
        adv_retry=ms()+750;
    } else {
        p->retry=0; p->retry_streak=0; central_resume=0; adv_retry=0;
        if(i<2 && p->valid && !p->ready) p->refresh_requested=true;
    }
    system_log_add("INFO","GAP","%s %s; bond retained",slot_name[i],paused?"paused":"resumed");
    char msg[64]; snprintf(msg,sizeof msg,"%s %s",slot_name[i],paused?"paused":"resumed"); status(msg);
}
static void command(command_t c) {
    switch(c.kind) {
    case CMD_SCAN_START: scan_start(); break;
    case CMD_SCAN_STOP: scan_stop(); break;
    case CMD_PAIR_INPUT: {
        int index=-1;
        for(unsigned j=0;j<state.scan_count;j++) if(state.scan[j].id==c.b) { index=(int)j; break; }
        if(synced && provisional<0 && !state.scanning && !scan_requested && pairing_slot<0 && output_slot<0 &&
           c.a<2 && !peer[c.a].paused && index>=0 && !peer[c.a].connected && !peer[c.a].valid &&
           by_addr(&candidates[index],0,4)<0) {
            pairing_slot=(int)c.a; pair_deadline=ms()+options[OPT_PAIR_SEC]*1000;
            if(connecting>=0) {
                queued_slot=(int)c.a; queued_addr=candidates[index]; input_queued=true; queued_retry=ms()+300;
                int rc=ble_gap_conn_cancel();
                if(rc && rc!=BLE_HS_EALREADY) {
                    input_queued=false; pairing_slot=-1;
                    status("Connection cancellation failed");
                    system_log_add("WARN","GAP","Connect cancel rc=%d",rc);
                } else status("Preparing input connection");
            } else connect_input(c.a,&candidates[index]);
        } else status("Scan result expired or input slot busy");
        break;
    }
    case CMD_ENROLL_OUTPUT:
        if(synced && provisional<0 && pairing_slot<0 && output_slot<0 && c.a<2 && !peer[c.a+2].connected && !peer[c.a+2].valid) {
            peer[c.a+2].paused=false;
            if(input_queued) { input_queued=false; queued_slot=-1; }
            if(connecting>=0) ble_gap_conn_cancel();
            if(state.scanning || scan_requested) scan_stop();
            output_slot=(int)c.a+2; pair_deadline=ms()+options[OPT_PAIR_SEC]*1000;
            status("Pair Tab5 from destination Bluetooth settings");
            /* Existing connectable advertising already serves this enrollment. */
            adv_retry=0;
        } else status("Destination already saved or pairing busy"); break;
    case CMD_TOGGLE_INPUT_PAUSE: {
        bool pause=!(peer[0].paused && peer[1].paused);
        for(int i=0;i<2;i++) set_paused(i,pause);
        break;
    }
    case CMD_TOGGLE_OUTPUT_PAUSE: {
        bool pause=!(peer[2].paused && peer[3].paused);
        for(int i=2;i<4;i++) set_paused(i,pause);
        break;
    }
    case CMD_TOGGLE_PEER_PAUSE:
        if(c.a<4) set_paused(c.a,!peer[c.a].paused);
        break;
    case CMD_REFRESH_PEER:
        if(c.a<4 && peer[c.a].valid) {
            int i=(int)c.a; set_paused(i,false);
            peer[i].refresh_requested=i<2;
            if(peer[i].connected) close_peer(i);
            peer[i].retry=ms()+1000; central_resume=ms()+750; adv_retry=ms()+750;
            status(i<2?"Refreshing saved input":"Reconnecting saved destination");
        }
        break;
    case CMD_TOGGLE_ROUTE:
        if(c.a<3) select_routes(router.selected^(1u<<c.a));
        /* fall through */
    case CMD_SELECT:
        if(c.kind==CMD_SELECT) select_routes(c.a);
        if(nv_ok) { uint32_t v=router.selected; nvs_set_u32(nv,"selection",v); nvs_commit(nv); }
        break;
    case CMD_FORGET:
        if(pairing_slot==(int)c.a || output_slot==(int)c.a || connecting==(int)c.a) cancel_pairing();
        forget((int)c.a); break;
    case CMD_PASSKEY:
        if(passkey_conn>=0 && state.passkey_pending && c.a<=999999) {
            struct ble_sm_io io={.action=BLE_SM_IOACT_INPUT}; io.passkey=c.a;
            ble_sm_inject_io((uint16_t)passkey_conn,&io);
            passkey_conn=-1; state.passkey_pending=false;
        } break;
    case CMD_CONFIRM:
        if(passkey_conn>=0 && state.confirm_pending) {
            struct ble_sm_io io={.action=BLE_SM_IOACT_NUMCMP}; io.numcmp_accept=c.a!=0;
            ble_sm_inject_io((uint16_t)passkey_conn,&io);
            passkey_conn=-1; state.confirm_pending=false;
        } break;
    case CMD_RESET_SELECTION:
        select_routes(1); if(nv_ok) { nvs_erase_key(nv,"selection"); nvs_commit(nv); } status("Selection reset to Tab5"); break;
    case CMD_CLEAR_SCAN:
        scan_stop();
        state.scan_count=0; memset(state.scan,0,sizeof state.scan); memset(candidates,0,sizeof candidates); status("Scan results cleared"); break;
    case CMD_FORGET_ALL:
    case CMD_RESET_ALL: {
        cancel_pairing(); if(state.scanning) ble_gap_disc_cancel(); state.scanning=false;
        for(int i=0;i<4;i++) forget(i);
        int rc=ble_store_clear(); system_log_add(rc?"WARN":"INFO","Settings","Clear Bluetooth bond store rc=%d",rc);
        if(c.kind==CMD_RESET_ALL) { select_routes(1); if(nv_ok) { esp_err_t er=nvs_erase_all(nv); if(er==ESP_OK) er=nvs_commit(nv); system_log_add(er?"WARN":"INFO","Settings","Reset Control NVS rc=%d",(int)er); } state.scan_count=0; memset(state.scan,0,sizeof state.scan); }
        status(rc?"Devices cleared; bond store error":c.kind==CMD_RESET_ALL?"All Control settings reset":"All devices forgotten"); break;
    }
    case CMD_CANCEL:
        cancel_pairing(); adv_retry=0; status("Pairing cancelled"); break;
    }
    publish();
}
static void tick_cb(struct ble_npl_event *ev) {
    (void)ev; command_t c;
    if(sync_waiting && !synced && expired(sync_deadline)) {
        sync_waiting=false; status("BLE HCI sync timeout; radio firmware may need update"); publish(); ESP_LOGW("control_ble","DIAG: %s",state.diagnostic);
    }
    while(xQueueReceive(commands,&c,0)==pdTRUE) command(c);
    if((pairing_slot>=0 || output_slot>=0) && expired(pair_deadline)) {
        cancel_pairing(); status("Pairing window expired");
    }
    if(synced) {
        reap_rejected();
        if(provisional>=0 && expired(provisional_deadline)) end_provisional("identity resolution timed out");
        if(connecting>=0 && expired(connect_deadline)) {
            if(!ble_gap_conn_active()) {
                int i=connecting; connecting=-1;
                if(pairing_slot==i && !input_queued) pairing_slot=-1;
                peer[i].retry=ms()+input_backoff(++peer[i].retry_streak);
                status("Input connection timed out");
                system_log_add("WARN","GAP","Cleared stale connection attempt for %s",slot_name[i]);
            } else {
                int rc=ble_gap_conn_cancel(); connect_deadline=ms()+3000;
                system_log_add("WARN","GAP","Connection timeout cancel rc=%d",rc);
            }
        }
        /* One notification per tick, round robin across hosts and report types. */
        static unsigned lane;
        for(unsigned n=0;expired(next_tx) && n<4;n++) {
            unsigned l=(lane+n)%4;
            tx_queue_t *q=&txq[l/2][l%2];
            if(q->count && expired(q->retry)) {
                flush_tx((int)(l/2)+2,(output_kind_t)(l%2)); next_tx=ms()+options[OPT_TX_MS]; lane=(l+1)%4; break;
            }
        }
        if(scan_requested && connecting<0) scan_start();
        if(input_queued && connecting<0 && output_slot<0 && !state.scanning && !scan_requested && provisional<0 && expired(queued_retry)) {
            int i=queued_slot; ble_addr_t addr=queued_addr;
            input_queued=false; queued_slot=-1;
            if(i>=0 && i<2 && (pairing_slot==i || peer[i].valid)) connect_input(i,&addr);
        }
        /* Retry closing links without discarding their saved identity. */
        bool closing=closing_rejected()!=0;
        for(int i=0;i<4;i++) {
            peer_t *p=&peer[i];
            if(p->connected && p->closing) {
                closing=true;
                if(expired(p->close_retry)) {
                    int rc=ble_gap_terminate(p->conn,BLE_ERR_REM_USER_CONN_TERM);
                    p->close_retry=ms()+3000;
                    if(rc && rc!=BLE_HS_EALREADY) system_log_add("WARN","GAP","%s terminate retry rc=%d",slot_name[i],rc);
                }
            } else if(i<2 && p->connected && !p->ready && ms()-p->connected_at>25000) {
                system_log_add("WARN","GAP","%s setup timed out; reconnecting",slot_name[i]); close_peer(i);
            }
        }
        if(!closing && pairing_slot<0 && output_slot<0 && provisional<0 && connecting<0 && !input_queued &&
           !state.scanning && !scan_requested && expired(central_resume) && expired(radio_quiet)) {
            /* An explicit refresh gets first choice, then rotate automatic retries. */
            int best=-1;
            for(unsigned pass=0;pass<2 && best<0;pass++) for(unsigned n=0;n<2;n++) {
                int i=(reconnect_cursor+n)%2; peer_t *p=&peer[i];
                if(!p->valid || p->paused || p->connected || !expired(p->retry)) continue;
                if(pass==0? p->refresh_requested : options[i==0?OPT_KEY_RECONNECT:OPT_MOUSE_RECONNECT]) { best=i; break; }
            }
            if(best>=0) {
                reconnect_cursor=(best+1)%2;
                peer[best].retry=ms()+15000; connect_input(best,&peer[best].addr);
            }
        }
        if(!closing) advertise();
    }
    if(ms()-last_publish>=100) { last_publish=ms(); publish(); }
    ble_npl_callout_reset(&tick,ble_npl_time_ms_to_ticks32(10));
}
static int gap_event(struct ble_gap_event *e,void *arg) {
    struct ble_gap_conn_desc d; int i;
    switch(e->type) {
    case BLE_GAP_EVENT_DISC: {
        if(!state.scanning) break;
        scan_reports++;
        struct ble_hs_adv_fields fields;
        if(ble_hs_adv_parse_fields(&fields,e->disc.data,e->disc.length_data)) break;
        bool hid=false;
        for(unsigned j=0;j<fields.num_uuids16;j++) if(ble_uuid_u16(&fields.uuids16[j].u)==0x1812) hid=true;
        if(hid) hid_reports++;
        if(!hid && !fields.name) break;
        unsigned n=state.scan_count;
        for(unsigned j=0;j<n;j++) if(!ble_addr_cmp(&candidates[j],&e->disc.addr)) { n=j; goto found; }
        if(n>=SCAN_MAX) {
            if(!hid) break;
            for(unsigned j=0;j<n;j++) if(!state.scan[j].hid) { n=j; break; }
            if(n>=SCAN_MAX) break;
            memset(&state.scan[n],0,sizeof state.scan[n]);
        } else state.scan_count++;
        candidates[n]=e->disc.addr;
        if(++scan_id==0) ++scan_id;
        state.scan[n].id=scan_id;
    found:
        state.scan[n].rssi=e->disc.rssi; state.scan[n].hid |= hid;
        if(fields.name && fields.name_len) {
            unsigned len=fields.name_len<31?fields.name_len:31;
            for(unsigned j=0;j<len;j++) { uint8_t ch=fields.name[j]; state.scan[n].name[j]=ch>=32 && ch<127?(char)ch:'?'; }
            state.scan[n].name[len]=0;
        } else if(!state.scan[n].name[0]) snprintf(state.scan[n].name,32,"BLE HID %u",n+1);
        publish(); break;
    }
    case BLE_GAP_EVENT_DISC_COMPLETE: {
        if(ble_gap_disc_active()) break;
        state.scanning=false; central_resume=ms()+15000;
        char message[64]; snprintf(message,sizeof message,"Scan complete: %u candidates",state.scan_count);
        if(pairing_slot<0 && output_slot<0 && connecting<0) status(message);
        publish(); ESP_LOGI("control_ble","DIAG: %s",state.diagnostic); break;
    }
    case BLE_GAP_EVENT_CONNECT:
        i=(int)(intptr_t)arg-1;
        if(i>=0 && i<2) { connecting=-1; radio_quiet=ms()+500; }
        if(e->connect.status) {
            system_log_add("WARN","GAP","%s connect failed status=0x%x",i>=0&&i<2?slot_name[i]:"Destination",e->connect.status);
            if(i>=0 && i<2) { peer[i].retry=ms()+input_backoff(++peer[i].retry_streak); if(pairing_slot==i && !input_queued) pairing_slot=-1; }
            status("Connection failed"); break;
        }
        if(ble_gap_conn_find(e->connect.conn_handle,&d)) break;
        if(i<0 || i>1) {
            i=by_addr(&d.peer_id_addr,2,4);
            if(i<0) i=output_slot;
            if(i>=2 && i<4 && peer[i].paused) { reject_link(d.conn_handle); break; }
            if(i<2 || i>3 || peer[i].connected) {
                bool saved_offline=false;
                for(int j=2;j<4;j++) saved_offline |= peer[j].valid && !peer[j].paused && !peer[j].connected && !peer[j].closing;
                if(i<2 && saved_offline && provisional<0 && output_slot<0) {
                    provisional=d.conn_handle; provisional_subs=0; provisional_deadline=ms()+10000;
                    int rc=ble_gap_security_initiate(d.conn_handle);
                    system_log_add("INFO","GAP","Private host link %u awaiting bonded identity; security rc=%d",d.conn_handle,rc);
                    status("Resolving bonded destination"); break;
                }
                system_log_add("INFO","GAP","Unenrolled or occupied host rejected; pair from Devices");
                reject_link(e->connect.conn_handle); break;
            }
        }
        if(i<2 && (peer[i].paused || (pairing_slot!=i && !peer[i].valid))) { reject_link(d.conn_handle); break; }
        peer[i].connected=true; peer[i].ready=false; peer[i].conn=e->connect.conn_handle;
        clear_tx(i);
        peer[i].connected_at=ms();
        peer[i].subscribed=0; peer[i].secured=false; peer[i].closing=false; peer[i].interval=d.conn_itvl;
        system_log_add("INFO","GAP","%s connected handle=%u interval=%u units",slot_name[i],d.conn_handle,d.conn_itvl);
        if(ble_gap_security_initiate(e->connect.conn_handle)) {
            /* Existing encrypted links can return EALREADY. */
            status("Security requested");
        }
        break;
    case BLE_GAP_EVENT_IDENTITY_RESOLVED:
        if(provisional==(int)e->identity_resolved.conn_handle &&
           !ble_gap_conn_find(e->identity_resolved.conn_handle,&d))
            bind_provisional(e->identity_resolved.conn_handle,&d);
        break;
    case BLE_GAP_EVENT_ENC_CHANGE:
        if(provisional==(int)e->enc_change.conn_handle) {
            if(e->enc_change.status || ble_gap_conn_find(e->enc_change.conn_handle,&d) ||
               !d.sec_state.encrypted || !d.sec_state.bonded) end_provisional("security failed");
            else bind_provisional(e->enc_change.conn_handle,&d);
            break;
        }
        i=by_conn(e->enc_change.conn_handle);
        if(i<0 || ble_gap_conn_find(e->enc_change.conn_handle,&d)) break;
        system_log_add(e->enc_change.status?"WARN":"INFO","Security","%s encryption rc=%d encrypted=%u bonded=%u",slot_name[i],e->enc_change.status,d.sec_state.encrypted,d.sec_state.bonded);
        if(peer[i].closing || peer[i].paused) break;
        if(e->enc_change.status || !d.sec_state.encrypted || !d.sec_state.bonded) {
            status("Pairing or encryption failed"); ble_gap_terminate(d.conn_handle,BLE_ERR_REM_USER_CONN_TERM); break;
        }
        bool already_secured=peer[i].secured; peer[i].secured=true;
        if(i<2) {
            if(pairing_slot!=i && (!peer[i].valid || ble_addr_cmp(&peer[i].addr,&d.peer_id_addr))) {
                ble_gap_terminate(d.conn_handle,BLE_ERR_REM_USER_CONN_TERM); break;
            }
            peer[i].addr=d.peer_id_addr; state.display_passkey=false; passkey_conn=-1;
            if(!already_secured) central_start(d.conn_handle,i==0);
        } else {
            if(output_slot!=i && (!peer[i].valid || ble_addr_cmp(&peer[i].addr,&d.peer_id_addr))) {
                ble_gap_terminate(d.conn_handle,BLE_ERR_REM_USER_CONN_TERM); break;
            }
            save_peer(i,&d.peer_id_addr); if(output_slot==i) output_slot=-1; state.display_passkey=false; passkey_conn=-1; status("Destination secured");
            update_ready();
        }
        break;
    case BLE_GAP_EVENT_SUBSCRIBE: {
        unsigned kind;
        if(provisional==(int)e->subscribe.conn_handle && hids_subscription(e->subscribe.attr_handle,e->subscribe.cur_notify,&kind)) {
            if(e->subscribe.cur_notify) provisional_subs|=1u<<kind;
            else provisional_subs&=~(1u<<kind);
            break;
        }
        i=by_conn(e->subscribe.conn_handle);
        if(i>=2 && hids_subscription(e->subscribe.attr_handle,e->subscribe.cur_notify,&kind)) {
            if(e->subscribe.cur_notify) peer[i].subscribed|=1u<<kind;
            else peer[i].subscribed&=~(1u<<kind);
            system_log_add("INFO","HID","%s %s subscription %s mask=%u",slot_name[i],kind==0?"keyboard":"mouse",e->subscribe.cur_notify?"on":"off",peer[i].subscribed);
            if(!e->subscribe.cur_notify) memset(&txq[i-2][kind],0,sizeof txq[i-2][kind]);
            if(!ble_gap_conn_find(peer[i].conn,&d)) peer[i].secured=d.sec_state.encrypted && d.sec_state.bonded;
            update_ready();
        } break;
    }
    case BLE_GAP_EVENT_CONN_UPDATE:
        i=by_conn(e->conn_update.conn_handle);
        if(i>=0 && !ble_gap_conn_find(e->conn_update.conn_handle,&d)) {
            peer[i].interval=d.conn_itvl;
            system_log_add("INFO","GAP","%s interval=%u units update rc=%d",slot_name[i],d.conn_itvl,e->conn_update.status);
        } break;
    case BLE_GAP_EVENT_NOTIFY_RX: {
        uint8_t data[512]; size_t n=OS_MBUF_PKTLEN(e->notify_rx.om);
        if(n<=sizeof data && !os_mbuf_copydata(e->notify_rx.om,0,n,data))
            central_notify(e->notify_rx.conn_handle,e->notify_rx.attr_handle,data,n);
        return 0;
    }
    case BLE_GAP_EVENT_PASSKEY_ACTION: {
        if(provisional==(int)e->passkey.conn_handle) { end_provisional("new pairing requires explicit enrollment"); break; }
        struct ble_sm_io io={0}; io.action=e->passkey.params.action;
        if(passkey_conn>=0 && passkey_conn!=e->passkey.conn_handle) { ble_gap_terminate(e->passkey.conn_handle,BLE_ERR_REM_USER_CONN_TERM); break; }
        if(io.action==BLE_SM_IOACT_INPUT || io.action==BLE_SM_IOACT_NUMCMP) {
            passkey_conn=e->passkey.conn_handle;
            state.passkey_pending=io.action==BLE_SM_IOACT_INPUT;
            state.confirm_pending=io.action==BLE_SM_IOACT_NUMCMP;
            state.passkey=e->passkey.params.numcmp;
        } else if(io.action==BLE_SM_IOACT_DISP) {
            /* Let NimBLE generate a random passkey and display it for entry on the peer. */
            uint32_t rnd=esp_random(); {
                passkey_conn=e->passkey.conn_handle;
                io.passkey=rnd%1000000; state.passkey=io.passkey; state.display_passkey=true; state.confirm_pending=false;
                status("Enter displayed passkey on peer"); ble_sm_inject_io(e->passkey.conn_handle,&io);
            }
        }
        break;
    }
    case BLE_GAP_EVENT_REPEAT_PAIRING:
        if(provisional==(int)e->repeat_pairing.conn_handle) end_provisional("repeat pairing requires enrollment");
        /* Re-pair only after explicit Forget and new enrollment. */
        return BLE_GAP_REPEAT_PAIRING_IGNORE;
    case BLE_GAP_EVENT_ADV_COMPLETE:
        /* Restart from the periodic host event, after GAP has completed. */
        adv_retry=ms()+250;
        system_log_add("INFO","GAP","Advertising complete reason=0x%x",e->adv_complete.reason);
        break;
    case BLE_GAP_EVENT_DISCONNECT:
        if(provisional==(int)e->disconnect.conn.conn_handle) { provisional=-1; provisional_subs=0; }
        for(unsigned j=0;j<8;j++) if(rejected[j].used && rejected[j].handle==e->disconnect.conn.conn_handle) rejected[j].used=false;
        i=by_conn(e->disconnect.conn.conn_handle);
        if(i>=0) {
            peer[i].disconnects++; peer[i].last_reason=e->disconnect.reason;
            system_log_add("WARN","GAP","%s disconnected reason=0x%x handle=%u",slot_name[i],e->disconnect.reason,e->disconnect.conn.conn_handle);
            peer[i].secured=false; peer[i].closing=false; clear_tx(i);
            if(i<2) {
                central_close(peer[i].conn);
                for(int d=0;d<2;d++) memset(&txq[d][i],0,sizeof txq[d][i]);
                router_reset_kind(&router,i==0?OUT_KEYBOARD:OUT_MOUSE);
            }
            if(!peer[i].valid && e->disconnect.conn.sec_state.bonded) ble_store_util_delete_peer(&e->disconnect.conn.peer_id_addr);
            if(pairing_slot==i) pairing_slot=-1;
            if(output_slot==i) output_slot=-1;
            uint32_t lifetime=ms()-peer[i].connected_at;
            if(lifetime>=30000) peer[i].retry_streak=0;
            else if(peer[i].retry_streak<4) peer[i].retry_streak++;
            uint32_t delay=input_backoff(peer[i].retry_streak);
            peer[i].connected=peer[i].ready=false; peer[i].subscribed=0;
            peer[i].retry=ms()+(peer[i].refresh_requested && peer[i].retry_streak<=1?1000:delay);
            central_resume=ms()+(peer[i].refresh_requested?1000:3000);
            system_log_add("INFO","GAP","%s lifetime=%u ms; reconnect delay=%u ms",slot_name[i],(unsigned)lifetime,(unsigned)delay);
        }
        if(passkey_conn==e->disconnect.conn.conn_handle) {
            passkey_conn=-1; state.passkey_pending=state.confirm_pending=state.display_passkey=false;
        }
        update_ready();
        /* Give the controller time to release buffers after a short-lived host link. */
        if(i>=2 && i<4 && peer[i].retry_streak) {
            unsigned pause=1000u << (peer[i].retry_streak>3?3:peer[i].retry_streak);
            adv_retry=ms()+pause;
        } else adv_retry=ms()+750;
        status("Link disconnected"); break;
    default: break;
    }
    publish(); return 0;
}
static void on_sync(void) {
    if(ble_hs_util_ensure_addr(0) || ble_hs_id_infer_auto(0,&own_addr)) {
        status("BLE address unavailable"); publish(); return;
    }
    synced=true; sync_waiting=false; adv_retry=0; adv_delay=250; status("BLE ready");
    publish(); ESP_LOGI("control_ble","DIAG: %s",state.diagnostic);
    /* Scanning is user initiated so startup can establish advertising first. */
    ble_npl_callout_reset(&tick,ble_npl_time_ms_to_ticks32(10));
}
static void on_reset(int reason) {
    adv_retry=0; adv_delay=250;
    host_resets++; system_log_add("WARN","BLE","Host reset reason=%d",reason); ESP_LOGW("control_ble","NimBLE host reset: %d",reason);
    memset(rejected,0,sizeof rejected); capacity_links=-1; provisional=-1; provisional_subs=0;
    synced=false; sync_waiting=true; sync_deadline=ms()+25000;
    connecting=pairing_slot=output_slot=passkey_conn=-1;
    scan_requested=input_queued=false; queued_slot=-1;
    state.scanning=state.passkey_pending=state.confirm_pending=state.display_passkey=false;
    for(int i=0;i<4;i++) { if(i<2 && peer[i].connected) central_close(peer[i].conn);
        peer[i].connected=peer[i].ready=peer[i].secured=peer[i].closing=false; peer[i].subscribed=0; clear_tx(i); }
    router_reset_input(&router); status("BLE host reset; resynchronizing"); update_ready();
}
static void host_task(void *arg) { (void)arg; nimble_port_run(); nimble_port_freertos_deinit(); }
void switch_ble_start(void) {
    commands=xQueueCreate(16,sizeof(command_t)); snapshots=xQueueCreate(1,sizeof(switch_state_t));
    local=xQueueCreate(64,sizeof(local_t));
    if(!commands || !snapshots || !local) { ESP_LOGE("control_ble","BLE queue allocation failed"); return; }
    router_init(&router,emit,NULL);
    if(nvs_flash_init()!=ESP_OK) { status("NVS unavailable"); publish(); return; }
    nv_ok=nvs_open("control",NVS_READWRITE,&nv)==ESP_OK;
    if(nv_ok) {
        uint32_t v; if(nvs_get_u32(nv,"selection",&v)==ESP_OK && (v & ROUTE_ALL)) router_select(&router,v);
        for(int i=0;i<4;i++) { char key[8]; size_t n=sizeof(ble_addr_t);
            snprintf(key,sizeof key,"peer%d",i);
            peer[i].valid=nvs_get_blob(nv,key,&peer[i].addr,&n)==ESP_OK && n==sizeof(ble_addr_t);
        }
    }
    if(settings_found()) router_select(&router,options[OPT_ROUTE]);
    else settings_save_route(router.selected);
    peer[0].paused=peer[1].paused=options[OPT_INPUT_PAUSE]!=0;
    if(!options[OPT_RADIO]) { status("Bluetooth disabled in pre-boot settings"); publish(); return; }
    central_init(input,central_result);
    /* WLAN_PWR_EN gates the C6 power supply on Tab5. Cycle it once
       before starting the hosted transport to clear retained warm-reset state. */
    status("C6 power cycle"); publish();
    esp_err_t err=bsp_feature_enable(BSP_FEATURE_WIFI,false);
    if(err!=ESP_OK) { ESP_LOGE("control_ble","C6 power off: %s",esp_err_to_name(err)); status("C6 power control failed"); publish(); return; }
    vTaskDelay(pdMS_TO_TICKS(350));
    err=bsp_feature_enable(BSP_FEATURE_WIFI,true);
    if(err!=ESP_OK) { ESP_LOGE("control_ble","C6 power on: %s",esp_err_to_name(err)); status("C6 power control failed"); publish(); return; }
    vTaskDelay(pdMS_TO_TICKS(500));
    status("C6 powered; starting SDIO"); publish();
    err=esp_hosted_connect_to_slave();
    if(err!=ESP_OK) { ESP_LOGE("control_ble","Hosted connect: %s",esp_err_to_name(err)); status("Hosted transport unavailable"); publish(); return; }
    transport_ok=true; status("SDIO ready; initializing radio"); publish();
    /* Hosted firmware older than 2.5.2 exposes an already-running controller.
       A rejected modern RPC does not by itself establish that HCI is unavailable.
       Try the standard NimBLE HCI synchronization; on_sync is the readiness gate. */
    err=esp_hosted_bt_controller_init(); controller_init_result=err;
    if(err==ESP_OK) {
        ESP_LOGI("control_ble","Modern controller init OK");
        err=esp_hosted_bt_controller_enable(); controller_enable_result=err;
        if(err!=ESP_OK) ESP_LOGW("control_ble","Controller enable: %s (0x%x); probing HCI",esp_err_to_name(err),(unsigned)err);
    } else {
        ESP_LOGW("control_ble","Controller init: %s (0x%x); trying legacy always-enabled HCI",esp_err_to_name(err),(unsigned)err);
    }
    status(err==ESP_OK?"Controller ready; starting NimBLE":"Trying legacy C6 Bluetooth HCI"); publish();
    int nimble_rc=nimble_port_init(); nimble_result=nimble_rc;
    if(nimble_rc!=0) { ESP_LOGE("control_ble","NimBLE init: %d",nimble_rc); status("NimBLE initialization failed"); publish(); return; }
    status("NimBLE initialized; registering HID"); publish();
    ble_hs_cfg.sync_cb=on_sync; ble_hs_cfg.reset_cb=on_reset;
    ble_hs_cfg.sm_io_cap=BLE_SM_IO_CAP_KEYBOARD_DISP;
    ble_hs_cfg.sm_bonding=1; ble_hs_cfg.sm_mitm=0; ble_hs_cfg.sm_sc=1;
    ble_hs_cfg.sm_our_key_dist=BLE_SM_PAIR_KEY_DIST_ENC|BLE_SM_PAIR_KEY_DIST_ID;
    ble_hs_cfg.sm_their_key_dist=BLE_SM_PAIR_KEY_DIST_ENC|BLE_SM_PAIR_KEY_DIST_ID;
    ble_hs_cfg.store_status_cb=ble_store_util_status_rr;
    extern void ble_store_config_init(void);
    ble_store_config_init();
    if(settings_clear_bonds_pending()) {
        int rc=ble_store_clear();
        system_log_add(rc?"WARN":"INFO","Settings","Pre-boot bond wipe rc=%d",rc);
        if(rc) { status("Bond reset failed; radio disabled"); publish(); return; }
        if(nv_ok) { nvs_erase_key(nv,"clear_bonds"); nvs_commit(nv); }
    }
    ble_svc_gap_init(); ble_svc_gatt_init(); ble_svc_gap_device_name_set("Control Tab5");
    ble_svc_gap_device_appearance_set(0x03c0);
    if(hids_init()) { status("HID service registration failed"); publish(); return; }
    ble_npl_callout_init(&tick,nimble_port_get_dflt_eventq(),tick_cb,NULL);
    sync_waiting=true; sync_deadline=ms()+25000;
    status("Waiting for BLE HCI synchronization"); publish();
    ble_npl_callout_reset(&tick,ble_npl_time_ms_to_ticks32(10));
    nimble_port_freertos_init(host_task);
}
bool switch_command(command_t c) { return commands && xQueueSend(commands,&c,0)==pdTRUE; }
bool switch_snapshot(switch_state_t *s) { return snapshots && xQueuePeek(snapshots,s,0)==pdTRUE; }
bool switch_local_input(output_kind_t *k,uint8_t data[8],size_t *len) {
    local_t e; if(!local || xQueueReceive(local,&e,0)!=pdTRUE) return false;
    *k=e.kind; *len=e.len; memcpy(data,e.data,e.len); return true;
}

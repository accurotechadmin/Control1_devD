#include "central.h"
#include "host/ble_hs.h"
#include "host/ble_gatt.h"
#include "os/os_mbuf.h"
#include <string.h>
#define CLIENTS 2
#define CHRS 20
typedef struct { uint16_t def,val,end,ccc; uint8_t id; bool input,report; } chr_t;
typedef struct {
    bool used,ready,keyboard;
    uint16_t conn,start,end,map_handle;
    chr_t chr[CHRS]; unsigned count,index;
    uint8_t map_bytes[1024]; size_t map_len;
    hid_map_t map;
} client_t;
static client_t clients[CLIENTS];
static central_input_fn on_input;
static central_result_fn on_result;
static client_t *find(uint16_t c) {
    for(unsigned i=0;i<CLIENTS;i++) if(clients[i].used && clients[i].conn==c) return &clients[i];
    return NULL;
}
static void fail(client_t *c) {
    if(!c || !c->used) return;
    uint16_t conn=c->conn; c->used=false;
    if(on_result) on_result(conn,false);
}
static bool uuid16(const ble_uuid_t *u,uint16_t v) {
    return ble_uuid_cmp(u,BLE_UUID16_DECLARE(v))==0;
}
static void next_report(client_t *c);
static int subscribed(uint16_t conn,const struct ble_gatt_error *err,struct ble_gatt_attr *attr,void *arg) {
    (void)attr; (void)arg; client_t *c=find(conn); if(!c) return 0;
    if(err->status) { fail(c); return 0; }
    c->index++; next_report(c); return 0;
}
static int ref_read(uint16_t conn,const struct ble_gatt_error *err,struct ble_gatt_attr *attr,void *arg) {
    (void)arg; client_t *c=find(conn); if(!c) return 0;
    uint8_t ref[2];
    if(err->status || !attr || OS_MBUF_PKTLEN(attr->om)!=2 ||
       os_mbuf_copydata(attr->om,0,2,ref)) { fail(c); return 0; }
    chr_t *ch=&c->chr[c->index]; ch->id=ref[0]; ch->input=ref[1]==1;
    if(!ch->input || !ch->ccc) { c->index++; next_report(c); return 0; }
    const uint8_t enable[]={1,0};
    if(ble_gattc_write_flat(conn,ch->ccc,enable,2,subscribed,NULL)) fail(c);
    return 0;
}
static int descriptor(uint16_t conn,const struct ble_gatt_error *err,uint16_t chr_val,
                      const struct ble_gatt_dsc *d,void *arg) {
    (void)chr_val; (void)arg; client_t *c=find(conn); if(!c) return 0;
    chr_t *ch=&c->chr[c->index];
    if(!err->status && d) {
        if(uuid16(&d->uuid.u,0x2902)) ch->ccc=d->handle;
        if(uuid16(&d->uuid.u,0x2908)) ch->end=d->handle; /* temporary ref handle */
    } else if(err->status==BLE_HS_EDONE) {
        uint16_t ref=ch->end;
        if(!ref || ble_gattc_read(conn,ref,ref_read,NULL)) { c->index++; next_report(c); }
    } else fail(c);
    return 0;
}
static void next_report(client_t *c) {
    while(c->index<c->count && !c->chr[c->index].report) c->index++;
    if(c->index==c->count) {
        bool usable=false;
        for(unsigned i=0;i<c->count;i++) if(c->chr[i].report && c->chr[i].input && c->chr[i].ccc)
            for(size_t j=0;j<c->map.count;j++) if(c->map.fields[j].report==c->chr[i].id &&
                (c->keyboard ? c->map.fields[j].kind==HID_KEY : c->map.fields[j].kind>=HID_BUTTON)) usable=true;
        if(!usable) { fail(c); return; }
        c->ready=true; if(on_result) on_result(c->conn,true); return;
    }
    chr_t *ch=&c->chr[c->index];
    uint16_t end=c->index+1<c->count ? c->chr[c->index+1].def-1 : c->end;
    ch->end=0;
    if(end<=ch->val) { c->index++; next_report(c); }
    else if(ble_gattc_disc_all_dscs(c->conn,ch->val,end,descriptor,NULL)) fail(c);
}
static int map_read(uint16_t conn,const struct ble_gatt_error *err,struct ble_gatt_attr *attr,void *arg) {
    (void)arg; client_t *c=find(conn); if(!c) return 0;
    if(!err->status && attr) {
        size_t n=OS_MBUF_PKTLEN(attr->om);
        if(attr->offset+n>sizeof c->map_bytes ||
           os_mbuf_copydata(attr->om,0,n,c->map_bytes+attr->offset)) { fail(c); return 0; }
        if(c->map_len<attr->offset+n) c->map_len=attr->offset+n;
    } else if(err->status==BLE_HS_EDONE) {
        if(!hid_parse(&c->map,c->map_bytes,c->map_len)) { fail(c); return 0; }
        c->index=0; next_report(c);
    } else fail(c);
    return 0;
}
static int characteristics(uint16_t conn,const struct ble_gatt_error *err,
                           const struct ble_gatt_chr *ch,void *arg) {
    (void)arg; client_t *c=find(conn); if(!c) return 0;
    if(!err->status && ch) {
        if(c->count>=CHRS) { fail(c); return 0; }
        chr_t *v=&c->chr[c->count++]; v->def=ch->def_handle; v->val=ch->val_handle;
        v->report=uuid16(&ch->uuid.u,0x2a4d);
        if(uuid16(&ch->uuid.u,0x2a4b)) c->map_handle=ch->val_handle;
    } else if(err->status==BLE_HS_EDONE) {
        if(!c->map_handle || ble_gattc_read_long(conn,c->map_handle,0,map_read,NULL)) fail(c);
    } else fail(c);
    return 0;
}
static int service(uint16_t conn,const struct ble_gatt_error *err,
                   const struct ble_gatt_svc *svc,void *arg) {
    (void)arg; client_t *c=find(conn); if(!c) return 0;
    if(!err->status && svc) { c->start=svc->start_handle; c->end=svc->end_handle; }
    else if(err->status==BLE_HS_EDONE) {
        if(!c->start || ble_gattc_disc_all_chrs(conn,c->start,c->end,characteristics,NULL)) fail(c);
    } else fail(c);
    return 0;
}
void central_init(central_input_fn input,central_result_fn result) { on_input=input; on_result=result; }
void central_start(uint16_t conn, bool keyboard) {
    if(find(conn)) return;
    for(unsigned i=0;i<CLIENTS;i++) if(!clients[i].used) {
        client_t *c=&clients[i]; memset(c,0,sizeof *c); c->used=true; c->conn=conn; c->keyboard=keyboard;
        if(ble_gattc_disc_svc_by_uuid(conn,BLE_UUID16_DECLARE(0x1812),service,NULL)) fail(c);
        return;
    }
    if(on_result) on_result(conn,false);
}
void central_notify(uint16_t conn,uint16_t handle,const uint8_t *data,size_t len) {
    client_t *c=find(conn); if(!c || !c->ready) return;
    for(unsigned i=0;i<c->count;i++) if(c->chr[i].report && c->chr[i].input && c->chr[i].val==handle) {
        hid_event_t e;
        if(hid_decode(&c->map,c->chr[i].id,data,len,&e) && on_input) {
            if(c->keyboard) e.mouse=false; else e.keyboard=false;
            if(e.keyboard || e.mouse) on_input(conn,&e);
        }
        return;
    }
}
void central_close(uint16_t conn) { client_t *c=find(conn); if(c) memset(c,0,sizeof *c); }

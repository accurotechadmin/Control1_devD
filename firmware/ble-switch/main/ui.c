#include "ble.h"
#include "settings.h"
#include "battery.h"
#include "power_history.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "system_log.h"
#include "esp_app_desc.h"
#include "esp_heap_caps.h"
#include "bsp/m5stack_tab5.h"
#include "lvgl.h"
#include "esp_log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BG 0x101923
#define PANEL 0x1c2a38
#define TEXT 0xf1f5fa
#define MUTED 0xa9b9c8
#define BLUE 0x245d9b
#define GREEN 0x176e56
#define AMBER 0xe5a84e

static lv_obj_t *screen,*page[5],*tabs[4],*route[3],*route_title[3],*route_detail[3];
static lv_obj_t *pause_inputs,*pause_outputs,*battery_label,*battery_detail,*inputs,*status_label,*radio_badge,*scan_btn,*diag_label,*diag_hint,*scan_rows[SCAN_MAX],*pair_mode,*scan_info;
static lv_obj_t *peer_pause[4],*peer_refresh[4],*pair_buttons[4],*forget_buttons[4],*device_state[4],*pass_label,*pass_entry,*keypad,*confirm_row,*pass_cancel;
static lv_obj_t *links_label,*log_label,*export_label,*summary_label,*settings_label,*reset_buttons[4],*clear_log_btn;
static lv_obj_t *current_label,*power_panel,*power_history_label,*power_reset_button;
static uint32_t power_reset_until,history_refresh;
static bool power_reset_pending;
static uint32_t log_refresh;
static int reset_confirm=-1;
static uint32_t reset_until;
static unsigned input_slot, active_page, return_page;
static uint32_t forget_until;
static int forget_slot=-1;
static bool prompt_open, have_snapshot, ui_dirty;
static switch_state_t current;
static lv_group_t *group;
static lv_indev_t *pointer,*keyboard;
typedef struct { lv_point_t point; lv_indev_state_t state; } pointer_sample_t;
typedef struct { uint32_t key; lv_indev_state_t state; } key_sample_t;
#define QSIZE 64
static pointer_sample_t pq[QSIZE],pcur;
static key_sample_t kq[QSIZE],kcur;
static unsigned ph,pt,kh,kt;
static char digits[7];

static void label_text(lv_obj_t *obj,const char *s) {
    if(obj && s && strcmp(lv_label_get_text(obj),s)) lv_label_set_text(obj,s);
}
static void paint(lv_obj_t *o,uint32_t c) {
    lv_obj_set_style_bg_color(o,lv_color_hex(c),LV_PART_MAIN);
}
static void enabled(lv_obj_t *o,bool yes) {
    if(yes) lv_obj_remove_state(o,LV_STATE_DISABLED); else lv_obj_add_state(o,LV_STATE_DISABLED);
}
static void command(command_kind_t k,unsigned a,unsigned b) {
    if(!switch_command((command_t){k,a,b})) label_text(status_label,"Command unavailable; wait for radio startup");
}
static lv_obj_t *label(lv_obj_t *parent,const char *s,const lv_font_t *font,uint32_t color) {
    lv_obj_t *l=lv_label_create(parent);
    lv_obj_set_width(l,LV_PCT(100)); lv_label_set_long_mode(l,LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_font(l,font,0); lv_obj_set_style_text_color(l,lv_color_hex(color),0);
    lv_label_set_text(l,s); return l;
}
static lv_obj_t *container(lv_obj_t *parent,bool row,uint32_t color) {
    lv_obj_t *o=lv_obj_create(parent); lv_obj_remove_style_all(o);
    lv_obj_set_width(o,LV_PCT(100)); lv_obj_set_height(o,LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(o,row?LV_FLEX_FLOW_ROW:LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(o,12,0); lv_obj_set_style_pad_column(o,12,0);
    lv_obj_set_style_bg_color(o,lv_color_hex(color),0);
    lv_obj_set_style_bg_opa(o,LV_OPA_COVER,0);
    lv_obj_set_style_radius(o,16,0);
    lv_obj_remove_flag(o,LV_OBJ_FLAG_SCROLLABLE);
    return o;
}
static lv_obj_t *button(lv_obj_t *parent,const char *text,lv_event_cb_t cb,void *arg) {
    lv_obj_t *b=lv_button_create(parent);
    lv_obj_set_width(b,LV_PCT(100)); lv_obj_set_height(b,76);
    lv_obj_set_style_radius(b,14,0); paint(b,BLUE);
    lv_obj_set_style_bg_color(b,lv_color_hex(0x273442),LV_STATE_DISABLED);
    lv_obj_set_style_text_color(b,lv_color_hex(MUTED),LV_STATE_DISABLED);
    lv_obj_t *l=lv_label_create(b); lv_obj_set_width(l,LV_PCT(96));
    lv_obj_set_style_text_font(l,&lv_font_montserrat_28,0);
    lv_obj_set_style_text_align(l,LV_TEXT_ALIGN_CENTER,0);
    lv_label_set_long_mode(l,LV_LABEL_LONG_DOT);
    lv_label_set_text(l,text); lv_obj_center(l);
    lv_obj_add_event_cb(b,cb,LV_EVENT_CLICKED,arg);
    if(group) lv_group_add_obj(group,b);
    return b;
}
static void button_text(lv_obj_t *b,const char *s) { if(b) label_text(lv_obj_get_child(b,0),s); }
static void show_page(unsigned p) {
    if(p>4) return;
    active_page=p; ui_dirty=true; log_refresh=0;
    for(unsigned i=0;i<5;i++) if(i==p) lv_obj_remove_flag(page[i],LV_OBJ_FLAG_HIDDEN);
        else lv_obj_add_flag(page[i],LV_OBJ_FLAG_HIDDEN);
    for(unsigned i=0;i<4;i++) { paint(tabs[i],i==p?GREEN:PANEL); enabled(tabs[i],p!=4); }
}
static void power_toggle(lv_event_t *e) {
    (void)e;
    if(lv_obj_has_flag(power_panel,LV_OBJ_FLAG_HIDDEN)) {
        lv_obj_remove_flag(power_panel,LV_OBJ_FLAG_HIDDEN);
        lv_obj_scroll_to_view(power_panel,LV_ANIM_ON);
    } else lv_obj_add_flag(power_panel,LV_OBJ_FLAG_HIDDEN);
}
static void power_reset(lv_event_t *e) {
    (void)e;
    uint32_t now=lv_tick_get();
    if(power_reset_pending && (int32_t)(power_reset_until-now)>0) {
        power_history_request_reset(); power_reset_pending=false;
        button_text(power_reset_button,"Reset power history");
    } else {
        power_reset_pending=true; power_reset_until=now+5000;
        button_text(power_reset_button,"Tap again to reset history");
    }
}
static void tab_click(lv_event_t *e) { if(!prompt_open) show_page((unsigned)(uintptr_t)lv_event_get_user_data(e)); }
static void route_click(lv_event_t *e) {
    unsigned i=(unsigned)(uintptr_t)lv_event_get_user_data(e);
    command(CMD_TOGGLE_ROUTE,i,0);
}
static void output_pause_click(lv_event_t *e) { (void)e; command(CMD_TOGGLE_OUTPUT_PAUSE,0,0); }
static void peer_pause_click(lv_event_t *e) { command(CMD_TOGGLE_PEER_PAUSE,(unsigned)(uintptr_t)lv_event_get_user_data(e),0); }
static void peer_refresh_click(lv_event_t *e) { command(CMD_REFRESH_PEER,(unsigned)(uintptr_t)lv_event_get_user_data(e),0); }
static void pause_click(lv_event_t *e) { (void)e; command(CMD_TOGGLE_INPUT_PAUSE,0,0); }
static void scan_click(lv_event_t *e) { (void)e; command(current.scanning || current.scan_pending?CMD_SCAN_STOP:CMD_SCAN_START,0,0); }
static void slot_click(lv_event_t *e) {
    input_slot=(unsigned)(uintptr_t)lv_event_get_user_data(e); ui_dirty=true;
    label_text(pair_mode,input_slot?"Choose a mouse":"Choose a keyboard");
    if(!current.scanning && !current.scan_count) command(CMD_SCAN_START,0,0);
    lv_obj_scroll_to_view(pair_mode,LV_ANIM_ON);
}
static void scan_result(lv_event_t *e) {
    unsigned row=(unsigned)(uintptr_t)lv_event_get_user_data(e);
    if(row<current.scan_count) command(CMD_PAIR_INPUT,input_slot,current.scan[row].id);
}
static void enroll(lv_event_t *e) { command(CMD_ENROLL_OUTPUT,(unsigned)(uintptr_t)lv_event_get_user_data(e),0); }
static void forget_peer(lv_event_t *e) {
    int slot=(int)(uintptr_t)lv_event_get_user_data(e); ui_dirty=true;
    if(forget_slot==slot && (int32_t)(forget_until-lv_tick_get())>0) {
        command(CMD_FORGET,(unsigned)slot,0); forget_slot=-1;
    } else { forget_slot=slot; forget_until=lv_tick_get()+5000; }
}
static const char *reset_names[]={"Reset selection","Clear scan results","Forget all devices","Reset all Control settings","Clear system log"};
static void reset_click(lv_event_t *e) {
    int i=(int)(uintptr_t)lv_event_get_user_data(e);
    if(reset_confirm==i && (int32_t)(reset_until-lv_tick_get())>0) {
        const command_kind_t cmds[]={CMD_RESET_SELECTION,CMD_CLEAR_SCAN,CMD_FORGET_ALL,CMD_RESET_ALL};
        if(i==4) system_log_clear(); else command(cmds[i],0,0);
        reset_confirm=-1; ui_dirty=true;
    } else { reset_confirm=i; reset_until=lv_tick_get()+5000; ui_dirty=true; }
}
static void export_click(lv_event_t *e) { (void)e; system_log_export(); log_refresh=0; }
static void all_route(lv_event_t *e) { (void)e; command(CMD_SELECT,ROUTE_ALL,0); }
static void local_route(lv_event_t *e) { (void)e; command(CMD_SELECT,1,0); }
static void cancel(lv_event_t *e) { (void)e; command(CMD_CANCEL,0,0); }
static void confirm(lv_event_t *e) { command(CMD_CONFIRM,(unsigned)(uintptr_t)lv_event_get_user_data(e),0); }
static void digit(lv_event_t *e) {
    unsigned d=(unsigned)(uintptr_t)lv_event_get_user_data(e);
    size_t n=strlen(digits);
    if(d==10) { if(n) digits[n-1]=0; }
    else if(d==11) { if(n==6) { command(CMD_PASSKEY,(unsigned)strtoul(digits,NULL,10),0); memset(digits,0,sizeof digits); } }
    else if(n<6) { digits[n]='0'+d; digits[n+1]=0; }
    label_text(pass_entry,digits);
}
static uint32_t keycode(uint8_t key,bool shift) {
    if(key>=4 && key<=29) return (shift?'A':'a')+key-4;
    if(key>=30 && key<=38) return (shift?"!@#$%^&*(":"123456789")[key-30];
    if(key==39) return shift?')':'0';
    switch(key) {
    case 40:return LV_KEY_ENTER; case 41:return LV_KEY_ESC; case 42:return LV_KEY_BACKSPACE;
    case 43:return LV_KEY_NEXT; case 44:return ' '; case 79:return LV_KEY_RIGHT;
    case 80:return LV_KEY_LEFT; case 81:return LV_KEY_DOWN; case 82:return LV_KEY_UP;
    default:return 0;
    }
}
static void pointer_read(lv_indev_t *ind,lv_indev_data_t *data) {
    (void)ind;
    if(pt!=ph) { pcur=pq[pt]; pt=(pt+1)%QSIZE; }
    data->point=pcur.point; data->state=pcur.state; data->continue_reading=pt!=ph;
}
static void keyboard_read(lv_indev_t *ind,lv_indev_data_t *data) {
    (void)ind;
    if(kt!=kh) { kcur=kq[kt]; kt=(kt+1)%QSIZE; }
    data->key=kcur.key; data->state=kcur.state; data->continue_reading=kt!=kh;
}
static void local_events(void) {
    output_kind_t kind; uint8_t d[8]; size_t n;
    static uint32_t down;
    static unsigned buttons;
    static lv_point_t pos={360,640};
    for(unsigned count=0;count<64 && switch_local_input(&kind,d,&n);count++) {
        if(kind==OUT_KEYBOARD && n==8) {
            uint32_t key=0;
            for(unsigned j=2;j<8 && !key;j++) key=keycode(d[j],(d[0]&0x22)!=0);
            if(key!=down) {
                if(down && (kh+1)%QSIZE!=kt) { kq[kh]=(key_sample_t){down,LV_INDEV_STATE_RELEASED}; kh=(kh+1)%QSIZE; }
                if(key && (kh+1)%QSIZE!=kt) { kq[kh]=(key_sample_t){key,LV_INDEV_STATE_PRESSED}; kh=(kh+1)%QSIZE; }
                down=key;
            }
        } else if(kind==OUT_MOUSE && n==4) {
            pos.x+= (int8_t)d[1]; pos.y+=(int8_t)d[2];
            if(pos.x<0) pos.x=0;
            if(pos.y<0) pos.y=0;
            int w=lv_display_get_horizontal_resolution(lv_display_get_default());
            int h=lv_display_get_vertical_resolution(lv_display_get_default());
            if(pos.x>=w) pos.x=w-1;
            if(pos.y>=h) pos.y=h-1;
            buttons=d[0]&1;
            if((ph+1)%QSIZE!=pt) { pq[ph]=(pointer_sample_t){pos,buttons?LV_INDEV_STATE_PRESSED:LV_INDEV_STATE_RELEASED}; ph=(ph+1)%QSIZE; }
        }
    }
}

static const char *peer_state(const switch_state_t *s,unsigned i) {
    if(s->paused&(1u<<i)) return (s->linked&(1u<<i))?"Pausing / disconnecting":(s->saved&(1u<<i))?"Paused / bond saved":"Paused / unpaired";
    if(s->reconnecting&(1u<<i)) return "Reconnecting / waiting";
    bool ready=i<2?(s->input_connected&(1u<<i)):(s->output_connected&(1u<<(i-2)));
    return ready?"Ready":(s->linked&(1u<<i))?"Linked / configuring":(s->saved&(1u<<i))?"Saved / offline":"Unpaired";
}
static void refresh(lv_timer_t *timer) {
    (void)timer; local_events();
    if((uint32_t)(lv_tick_get()-log_refresh)>=500 || log_refresh==0) {
        log_refresh=lv_tick_get(); static char log[2600],ex[160];
        battery_status_t power=battery_status(); char bat[96];
        if(power.valid) snprintf(bat,sizeof bat,"%s %.2f V",
            power.charge_known && power.charging?LV_SYMBOL_CHARGE:LV_SYMBOL_BATTERY_EMPTY,power.mv/1000.0);
        else snprintf(bat,sizeof bat,"Battery --");
        label_text(battery_label,bat);
        lv_obj_set_style_text_color(battery_label,lv_color_hex(power.charge_known && power.charging?0x74e2ba:power.valid && !power.percent_valid?AMBER:MUTED),0);
        if(power.charge_known) {
            if(abs(power.current_ma)>=1000) snprintf(bat,sizeof bat,"%+.2f A",power.current_ma/1000.0);
            else snprintf(bat,sizeof bat,"%+d mA",power.current_ma);
        } else snprintf(bat,sizeof bat,"-- mA");
        label_text(current_label,bat);
        if(power.valid && !power.percent_valid)
            snprintf(bat,sizeof bat,"Battery sense: %u mV | %s",power.mv,power.charge_known && power.charging?"Charging current detected":"Outside 2S range; charge unconfirmed");
        else if(power.valid)
            snprintf(bat,sizeof bat,"Battery: %u mV | ~%u%% | %s%d mA",power.mv,power.percent,power.charge_known?"":"Unknown / ",power.current_ma);
        else snprintf(bat,sizeof bat,"Battery voltage unavailable | Check monitor");
        label_text(battery_detail,bat);
        if(active_page==3 && power_panel && !lv_obj_has_flag(power_panel,LV_OBJ_FLAG_HIDDEN) && (uint32_t)(lv_tick_get()-history_refresh)>=3000) {
            history_refresh=lv_tick_get(); static char history_text[4096];
            power_history_format(history_text,sizeof history_text); label_text(power_history_label,history_text);
        }
        if(power_reset_pending && (int32_t)(power_reset_until-lv_tick_get())<=0) {
            power_reset_pending=false; button_text(power_reset_button,"Reset power history");
        }
        if(active_page==2) { system_log_text(log,sizeof log); label_text(log_label,log); }
        system_log_export_status(ex,sizeof ex); label_text(export_label,ex);
    }
    if(reset_confirm>=0 && (int32_t)(reset_until-lv_tick_get())<=0) { reset_confirm=-1; ui_dirty=true; }
    static switch_state_t s;
    if(!switch_snapshot(&s)) return;
    if(forget_slot>=0 && (int32_t)(forget_until-lv_tick_get())<=0) { forget_slot=-1; ui_dirty=true; }
    bool changed=!have_snapshot || memcmp(&current,&s,sizeof s)!=0;
    if(!changed && !ui_dirty) return;
    current=s; have_snapshot=true; ui_dirty=false;
    const char *names[]={"Tab5","Surface","Phone"};
    char b[256];
    snprintf(b,sizeof b,"%u / 4 Bluetooth links  |  %u destination(s) selected",s.active_links,(unsigned)__builtin_popcount(s.selected)); label_text(summary_label,b);
    snprintf(b,sizeof b,"Selection: %s%s%s\nSaved devices: %u / 4",s.selected&1?"Tab5 ":"",s.selected&2?"Surface ":"",s.selected&4?"Phone":"",(unsigned)__builtin_popcount(s.saved)); label_text(settings_label,b);
    for(unsigned j=0;j<4;j++) { button_text(reset_buttons[j],reset_confirm==(int)j?"Tap again to confirm":reset_names[j]); enabled(reset_buttons[j],s.ble_ready); }
    button_text(clear_log_btn,reset_confirm==4?"Tap again to clear":reset_names[4]);
    for(unsigned i=0;i<3;i++) {
        bool choose=(s.selected&(1u<<i))!=0, ready=(s.ready&(1u<<i))!=0;
        snprintf(b,sizeof b,"%s   %s",names[i],choose?"[SELECTED]":"");
        label_text(route_title[i],b);
        snprintf(b,sizeof b,"%s | %s | K:%s M:%s",ready?(i?"Linked":"Local"):"Offline",
            choose?(ready?"Routing on":"Waiting"):"Routing off",s.keyboard_ready&(1u<<i)?"yes":"no",s.mouse_ready&(1u<<i)?"yes":"no");
        label_text(route_detail[i],b);
        paint(route[i],choose?GREEN:PANEL); enabled(route[i],s.ble_ready);
    }
    snprintf(b,sizeof b,"Keyboard: %s\nMouse: %s",peer_state(&s,0),peer_state(&s,1));
    label_text(inputs,b);
    label_text(radio_badge,s.ble_ready?"BLUETOOTH READY":"BLUETOOTH STARTUP / OFFLINE");
    lv_obj_set_style_text_color(radio_badge,lv_color_hex(s.ble_ready?0x74e2ba:AMBER),0);
    label_text(status_label,s.status[0]?s.status:"Starting Bluetooth");
    label_text(diag_label,s.diagnostic);
    if(active_page==2) label_text(links_label,s.links);
    label_text(diag_hint,s.ble_ready?"HCI synchronized. Scan devices in Devices.":"Bluetooth is unavailable until HCI synchronizes. Photograph the codes on this page.");
    if(forget_slot>=0 && (int32_t)(forget_until-lv_tick_get())<=0) forget_slot=-1;
    button_text(pause_inputs,s.input_paused?"Resume keyboard and mouse":"Pause keyboard and mouse"); enabled(pause_inputs,s.ble_ready);
    button_text(pause_outputs,(s.paused&12)==12?"Resume both destinations":"Pause both destinations"); enabled(pause_outputs,s.ble_ready);
    const char *pair_names[]={"Choose keyboard","Choose mouse","Pair Surface","Pair Phone"};
    for(unsigned i=0;i<4;i++) {
        label_text(device_state[i],peer_state(&s,i));
        enabled(pair_buttons[i],s.ble_ready && !(s.saved&(1u<<i)) && !s.pairing && !(s.paused&(1u<<i)));
        button_text(peer_pause[i],s.paused&(1u<<i)?"Resume":"Pause"); enabled(peer_pause[i],s.ble_ready && ((s.saved|s.linked|s.paused)&(1u<<i)));
        button_text(peer_refresh[i],i<2?"Refresh input":"Reconnect"); enabled(peer_refresh[i],s.ble_ready && (s.saved&(1u<<i)));
        enabled(forget_buttons[i],s.ble_ready && (s.saved&(1u<<i)));
        button_text(pair_buttons[i],pair_names[i]);
        button_text(forget_buttons[i],forget_slot==(int)i?"Confirm forget":"Forget");
        if(s.saved&(1u<<i)) lv_obj_remove_flag(forget_buttons[i],LV_OBJ_FLAG_HIDDEN);
        else lv_obj_add_flag(forget_buttons[i],LV_OBJ_FLAG_HIDDEN);
    }
    enabled(scan_btn,s.ble_ready && !s.pairing);
    button_text(scan_btn,!s.ble_ready?"Bluetooth unavailable":(s.scanning || s.scan_pending)?"Stop scan":"Scan again");
    snprintf(b,sizeof b,"Choose a %s",input_slot?"mouse":"keyboard"); label_text(pair_mode,b);
    snprintf(b,sizeof b,"%u candidates%s. %s",s.scan_count,s.scan_pending?" / waiting":s.scanning?" / scanning":"",s.scanning || s.scan_pending?"Stop the scan to select.":"Put your device in BLE pairing mode.");
    label_text(scan_info,b);
    for(unsigned i=0;i<SCAN_MAX;i++) {
        if(s.ble_ready && i<s.scan_count) {
            snprintf(b,sizeof b,"%s%s  (%d dBm)",s.scan[i].hid?"HID | ":"",s.scan[i].name,s.scan[i].rssi);
            button_text(scan_rows[i],b); lv_obj_remove_flag(scan_rows[i],LV_OBJ_FLAG_HIDDEN);
            enabled(scan_rows[i],!s.scanning && !s.scan_pending && !s.pairing && !((s.saved|s.paused)&(1u<<input_slot)));
        } else lv_obj_add_flag(scan_rows[i],LV_OBJ_FLAG_HIDDEN);
    }
    if(s.passkey_pending || s.confirm_pending || s.display_passkey) {
        if(!prompt_open) { return_page=active_page; prompt_open=true; memset(digits,0,sizeof digits); label_text(pass_entry,""); show_page(4); }
        if(s.display_passkey) snprintf(b,sizeof b,"Enter %06lu on the other device",(unsigned long)s.passkey);
        else if(s.confirm_pending) snprintf(b,sizeof b,"Confirm matching code %06lu",(unsigned long)s.passkey);
        else snprintf(b,sizeof b,"Enter the six-digit code shown by the other device");
        label_text(pass_label,b);
        if(s.passkey_pending) { lv_obj_remove_flag(keypad,LV_OBJ_FLAG_HIDDEN); lv_obj_remove_flag(pass_entry,LV_OBJ_FLAG_HIDDEN); }
        else { lv_obj_add_flag(keypad,LV_OBJ_FLAG_HIDDEN); lv_obj_add_flag(pass_entry,LV_OBJ_FLAG_HIDDEN); }
        if(s.confirm_pending) lv_obj_remove_flag(confirm_row,LV_OBJ_FLAG_HIDDEN); else lv_obj_add_flag(confirm_row,LV_OBJ_FLAG_HIDDEN);
    } else if(prompt_open) { prompt_open=false; show_page(return_page<4?return_page:1); }
}
static void device_card(lv_obj_t *parent,unsigned i,const char *name) {
    lv_obj_t *card=container(parent,false,PANEL); lv_obj_set_style_pad_all(card,14,0);
    label(card,name,&lv_font_montserrat_32,TEXT);
    device_state[i]=label(card,"Unpaired",&lv_font_montserrat_24,MUTED);
    lv_obj_t *row=container(card,true,PANEL);
    pair_buttons[i]=button(row,"Pair",i<2?slot_click:enroll,(void *)(uintptr_t)(i<2?i:i-2));
    lv_obj_set_flex_grow(pair_buttons[i],2); lv_obj_set_width(pair_buttons[i],0);
    forget_buttons[i]=button(row,"Forget",forget_peer,(void *)(uintptr_t)i);
    lv_obj_set_flex_grow(forget_buttons[i],1); lv_obj_set_width(forget_buttons[i],0);
    enabled(pair_buttons[i],false); lv_obj_add_flag(forget_buttons[i],LV_OBJ_FLAG_HIDDEN);
    lv_obj_t *manage=container(card,true,PANEL);
    peer_pause[i]=button(manage,"Pause",peer_pause_click,(void *)(uintptr_t)i);
    peer_refresh[i]=button(manage,i<2?"Refresh input":"Reconnect",peer_refresh_click,(void *)(uintptr_t)i);
    lv_obj_set_width(peer_pause[i],0); lv_obj_set_flex_grow(peer_pause[i],1);
    lv_obj_set_width(peer_refresh[i],0); lv_obj_set_flex_grow(peer_refresh[i],1);
    enabled(peer_pause[i],false); enabled(peer_refresh[i],false);
}
/* The app task waits here before creating the dashboard or initializing BLE.
   LVGL callbacks only set flags; SD transactions run outside the display lock. */
static volatile unsigned boot_action;
static lv_obj_t *boot_values[OPT_COUNT];
static void boot_action_cb(lv_event_t *e) { boot_action=(unsigned)(uintptr_t)lv_event_get_user_data(e); }
static void boot_adjust(lv_event_t *e) {
    unsigned i=(unsigned)(uintptr_t)lv_event_get_user_data(e);
    if(i>=OPT_COUNT) return;
    unsigned v=options[i]+option_step[i];
    options[i]=v>option_max[i]?option_min[i]:v;
    char t[96]; snprintf(t,sizeof t,"%s: %u",option_names[i],options[i]);
    if(i==OPT_ROUTE) { unsigned a=options[i]; snprintf(t,sizeof t,"Default: %s%s%s",a&1?"Tab5 ":"",a&2?"Surface ":"",a&4?"Phone":""); }
    button_text(boot_values[i],t);
}
static void boot_options(void) {
    lv_obj_t *root=lv_screen_active();
    if(!settings_found()) {
        bsp_display_unlock(); settings_save(); bsp_display_lock(0); return;
    }
    boot_action=0;
    lv_obj_t *prompt=button(root,"Settings found - tap for boot options",boot_action_cb,(void *)1);
    lv_obj_set_size(prompt,LV_PCT(95),LV_PCT(90)); lv_obj_center(prompt);
    bsp_display_unlock();
    for(unsigned i=0;i<30 && !boot_action;i++) vTaskDelay(pdMS_TO_TICKS(100));
    bsp_display_lock(0); lv_obj_delete(prompt);
    if(!boot_action) return;
    lv_obj_t *panel=lv_obj_create(root); lv_obj_set_size(panel,LV_PCT(100),LV_PCT(100));
    lv_obj_set_flex_flow(panel,LV_FLEX_FLOW_COLUMN);
    lv_obj_set_scroll_dir(panel,LV_DIR_VER); lv_obj_set_style_pad_row(panel,8,0);
    label(panel,"Pre-boot options",&lv_font_montserrat_40,0x233344);
    label(panel,"Startup paused. Tap a value to cycle its choices. Save to continue or reboot.",&lv_font_montserrat_24,0x233344);
    for(unsigned i=0;i<OPT_COUNT;i++) {
        char t[100];
        if(i==OPT_ROUTE) { unsigned a=options[i]; snprintf(t,sizeof t,"Default: %s%s%s",a&1?"Tab5 ":"",a&2?"Surface ":"",a&4?"Phone":""); }
        else snprintf(t,sizeof t,"%s: %u",option_names[i],options[i]);
        boot_values[i]=button(panel,t,boot_adjust,(void *)(uintptr_t)i);
        lv_obj_set_style_text_font(lv_obj_get_child(boot_values[i],0),&lv_font_montserrat_24,0);
    }
    lv_obj_t *msg=label(panel,"Ready to save.",&lv_font_montserrat_24,0x233344);
    lv_obj_t *save=button(panel,"Save and continue boot",boot_action_cb,(void *)2);
    button(panel,"Clear all settings (tap twice)",boot_action_cb,(void *)3);
    button(panel,"Reboot",boot_action_cb,(void *)4);
    boot_action=0; bool confirm=false;
    for(;;) {
        bsp_display_unlock(); vTaskDelay(pdMS_TO_TICKS(100));
        unsigned action=boot_action; boot_action=0;
        bool ok=false;
        if(action==2) ok=settings_save();
        if(action==3 && confirm) ok=settings_clear();
        if(action==4) esp_restart();
        bsp_display_lock(0);
        if(action==2) { if(ok) { lv_obj_delete(panel); return; } label_text(msg,"Save failed. Check SD card; startup remains paused."); }
        if(action==3) {
            if(!confirm) { confirm=true; label_text(msg,"Tap Clear all settings again to remove everything in /set and reset Control bonds."); }
            else {
                confirm=false;
                label_text(msg,ok?"SD settings cleared; bonds marked for reset. Tap Reboot.":"Clear incomplete. Check SD card or NVS, then retry.");
                if(ok) { enabled(save,false); for(unsigned i=0;i<OPT_COUNT;i++) enabled(boot_values[i],false); }
            }
        } else if(action) confirm=false;
    }
}
bool switch_ui_start(void) {
    ESP_LOGI("control_ui","Starting Tab5 display");
    lv_display_t *disp=bsp_display_start();
    if(!disp) { ESP_LOGE("control_ui","BSP display start failed"); return false; }
    esp_err_t err=bsp_display_backlight_on();
    ESP_LOGI("control_ui","Backlight on: %s",esp_err_to_name(err));
    if(!bsp_display_lock(1000)) { ESP_LOGE("control_ui","Display lock timeout"); return false; }
#if LV_USE_STDLIB_MALLOC == LV_STDLIB_BUILTIN
    /* LVGL 9.2.2 sizes TLSF's maximum block from LV_MEM_SIZE plus
       LV_MEM_POOL_EXPAND_SIZE. A single 192 KiB pool is too large
       for a standard 64 KiB configuration, even when PSRAM is free.
       Add individually legal pools instead; keep the original BSP pool. */
    const size_t budget=192*1024;
    size_t chunk=(LV_MEM_SIZE+LV_MEM_POOL_EXPAND_SIZE)/2;
    if(chunk>32*1024) chunk=32*1024;
    chunk &= ~(size_t)7;
    size_t added=0; unsigned parts=0;
    lv_mem_monitor_t before; lv_mem_monitor(&before);
    ESP_LOGI("control_ui","LVGL before expansion total=%u free=%u, SPIRAM free=%u largest=%u, chunk=%u",
        (unsigned)before.total_size,(unsigned)before.free_size,
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT),(unsigned)chunk);
    while(chunk>=1024 && added+chunk<=budget) {
        void *p=heap_caps_malloc(chunk,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
        if(!p) { ESP_LOGW("control_ui","PSRAM allocation failed for %u-byte pool",(unsigned)chunk); break; }
        if(!lv_mem_add_pool(p,chunk)) {
            ESP_LOGW("control_ui","LVGL rejected %u-byte pool",(unsigned)chunk); free(p); break;
        }
        added+=chunk; parts++;
    }
    lv_mem_monitor_t m; lv_mem_monitor(&m);
    ESP_LOGI("control_ui","LVGL pool expanded: %u chunks, added=%u total=%u free=%u",
        parts,(unsigned)added,(unsigned)m.total_size,(unsigned)m.free_size);
    if(m.free_size<64*1024) {
        ESP_LOGE("control_ui","Insufficient UI heap for full dashboard; radio not started");
        lv_obj_t *msg=lv_label_create(lv_screen_active());
        if(msg) { lv_label_set_text(msg,"Control: insufficient UI memory\\nSee USB serial monitor"); lv_obj_center(msg); }
        bsp_display_unlock(); return false;
    }
#endif
    boot_options();
    bsp_display_brightness_set(options[OPT_BRIGHT]);
    ESP_LOGI("control_ui","Creating dashboard widgets");
    group=lv_group_create(); lv_group_set_default(group);
    screen=lv_screen_active(); lv_obj_set_flex_flow(screen,LV_FLEX_FLOW_COLUMN);
    lv_obj_remove_flag(screen,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_pad_all(screen,20,0); lv_obj_set_style_pad_row(screen,12,0);
    paint(screen,BG); lv_obj_set_style_text_color(screen,lv_color_hex(TEXT),0);
    lv_obj_set_style_text_font(screen,&lv_font_montserrat_28,0);
    lv_obj_t *header=container(screen,true,BG);
    lv_obj_t *heading=label(header,"Control",&lv_font_montserrat_40,TEXT);
    lv_obj_set_width(heading,0); lv_obj_set_flex_grow(heading,1);
    battery_label=label(header,LV_SYMBOL_BATTERY_EMPTY " --%",&lv_font_montserrat_28,MUTED);
    lv_obj_set_width(battery_label,LV_SIZE_CONTENT);
    lv_obj_set_style_text_align(battery_label,LV_TEXT_ALIGN_RIGHT,0);
    current_label=label(header,"-- mA",&lv_font_montserrat_24,0x62b5ff);
    lv_obj_set_width(current_label,LV_SIZE_CONTENT);
    radio_badge=label(screen,"BLUETOOTH STARTUP",&lv_font_montserrat_24,AMBER);
    status_label=label(screen,"Starting Bluetooth",&lv_font_montserrat_28,TEXT);
    lv_obj_t *nav=container(screen,true,BG);
    const char *tab_names[]={"Control","Devices","Status","Settings"};
    for(unsigned i=0;i<4;i++) {
        tabs[i]=button(nav,tab_names[i],tab_click,(void *)(uintptr_t)i);
        lv_obj_set_width(tabs[i],0); lv_obj_set_flex_grow(tabs[i],1);
        lv_obj_set_height(tabs[i],68);
        lv_obj_set_style_text_font(lv_obj_get_child(tabs[i],0),&lv_font_montserrat_24,0);
    }
    for(unsigned i=0;i<5;i++) {
        page[i]=container(screen,false,BG);
        lv_obj_set_height(page[i],0); lv_obj_set_flex_grow(page[i],1);
        lv_obj_add_flag(page[i],LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_scroll_dir(page[i],LV_DIR_VER);
    }
    label(page[0],"Destinations",&lv_font_montserrat_32,TEXT);
    label(page[0],"Tap to select one or several destinations.",&lv_font_montserrat_24,MUTED);
    summary_label=label(page[0],"0 / 4 Bluetooth links",&lv_font_montserrat_24,MUTED);
    const char *names[]={"Tab5","Surface","Phone"};
    for(unsigned i=0;i<3;i++) {
        route[i]=lv_button_create(page[0]); lv_obj_set_width(route[i],LV_PCT(100)); lv_obj_set_height(route[i],112);
        lv_obj_set_style_radius(route[i],16,0); lv_obj_set_style_pad_all(route[i],14,0); lv_obj_set_flex_flow(route[i],LV_FLEX_FLOW_COLUMN);
        paint(route[i],i==0?GREEN:PANEL);
        route_title[i]=label(route[i],names[i],&lv_font_montserrat_32,TEXT);
        route_detail[i]=label(route[i],"Waiting",&lv_font_montserrat_24,MUTED);
        lv_obj_add_event_cb(route[i],route_click,LV_EVENT_CLICKED,(void *)(uintptr_t)i); lv_group_add_obj(group,route[i]);
        enabled(route[i],false);
    }
    lv_obj_t *quick=container(page[0],true,BG);
    lv_obj_t *all=button(quick,"Select all",all_route,NULL); lv_obj_set_width(all,0); lv_obj_set_flex_grow(all,1);
    lv_obj_t *only=button(quick,"Tab5 only",local_route,NULL); lv_obj_set_width(only,0); lv_obj_set_flex_grow(only,1);
    label(page[0],"Input devices",&lv_font_montserrat_32,TEXT);
    inputs=label(page[0],"Keyboard: Unpaired\nMouse: Unpaired",&lv_font_montserrat_28,TEXT);
    button(page[0],"Manage devices",tab_click,(void *)1);
    button(page[0],"Radio diagnostics",tab_click,(void *)2);
    ESP_LOGI("control_ui","Control widgets complete");
    label(page[1],"Radio testing",&lv_font_montserrat_32,TEXT);
    label(page[1],"Pause any device to free a radio slot. Refresh a saved input without forgetting it. New destination pairing may pause an input if the radio is full.",&lv_font_montserrat_24,MUTED);
    pause_inputs=button(page[1],"Pause keyboard and mouse",pause_click,NULL);
    pause_outputs=button(page[1],"Pause both destinations",output_pause_click,NULL);
    label(page[1],"Keyboard & mouse",&lv_font_montserrat_32,TEXT);
    device_card(page[1],0,"Keyboard"); device_card(page[1],1,"Mouse");
    pair_mode=label(page[1],"Choose a keyboard",&lv_font_montserrat_32,TEXT);
    scan_info=label(page[1],"Scan results appear here.",&lv_font_montserrat_24,MUTED);
    scan_btn=button(page[1],"Bluetooth unavailable",scan_click,NULL); enabled(scan_btn,false);
    for(unsigned i=0;i<SCAN_MAX;i++) { scan_rows[i]=button(page[1],"Device",scan_result,(void *)(uintptr_t)i); lv_obj_add_flag(scan_rows[i],LV_OBJ_FLAG_HIDDEN); }
    label(page[1],"Destination hosts",&lv_font_montserrat_32,TEXT);
    label(page[1],"Tap Pair Surface or Pair Phone first, then select Control Tab5 in that host's Bluetooth settings. Keep the first host connected.",&lv_font_montserrat_24,MUTED);
    device_card(page[1],2,"Surface"); device_card(page[1],3,"Phone");
    button(page[1],"Cancel pairing",cancel,NULL);
    ESP_LOGI("control_ui","Device widgets complete");
    label(page[2],"System diagnostics",&lv_font_montserrat_32,TEXT);
    label(page[2],esp_app_get_description()->version,&lv_font_montserrat_24,MUTED);
    battery_detail=label(page[2],"Battery monitor starting...",&lv_font_montserrat_24,MUTED);
    lv_obj_t *diag=container(page[2],false,PANEL); lv_obj_set_style_pad_all(diag,18,0);
    diag_label=label(diag,"Diagnostics starting...",&lv_font_montserrat_28,TEXT);
    diag_hint=label(page[2],"Waiting for the radio.",&lv_font_montserrat_24,MUTED);
    label(page[2],"SDIO = C6 transport. Init / Enable = controller commands. HCI = Bluetooth host sync. RX = advertisements; HID = advertised HID service.",&lv_font_montserrat_24,MUTED);
    label(page[2],"Start discovery from Devices. Stop scan to select a result.",&lv_font_montserrat_24,MUTED);
    label(page[2],"Link details",&lv_font_montserrat_32,TEXT);
    label(page[2],"4 host slots; radio capacity is not yet proven. K/M = subscribed keyboard/mouse; TX and errors are counts.",&lv_font_montserrat_24,MUTED);
    links_label=label(page[2],"Waiting for link data",&lv_font_montserrat_24,TEXT);
    label(page[2],"Live system log",&lv_font_montserrat_32,TEXT);
    label(page[2],"Latest 12 events; export includes up to 192. No typed keys or pairing codes.",&lv_font_montserrat_24,MUTED);
    button(page[2],"Export log to SD",export_click,NULL);
    export_label=label(page[2],"No export yet",&lv_font_montserrat_24,MUTED);
    clear_log_btn=button(page[2],"Clear system log",reset_click,(void *)4);
    log_label=label(page[2],"Waiting for events",&lv_font_montserrat_24,TEXT);
    button(page[2],"Open devices",tab_click,(void *)1);
    ESP_LOGI("control_ui","Diagnostic widgets complete");
    label(page[3],"Settings & recovery",&lv_font_montserrat_32,TEXT);
    settings_label=label(page[3],"Loading saved settings",&lv_font_montserrat_28,TEXT);
    button(page[3],"Power / battery history",power_toggle,NULL);
    power_panel=container(page[3],false,PANEL);
    label(power_panel,"Power history",&lv_font_montserrat_32,TEXT);
    label(power_panel,"Positive current enters the battery. Hourly and boot samples; recent 48 retained.",&lv_font_montserrat_24,MUTED);
    power_history_label=label(power_panel,"Loading history",&lv_font_montserrat_24,TEXT);
    power_reset_button=button(power_panel,"Reset power history",power_reset,NULL);
    lv_obj_add_flag(power_panel,LV_OBJ_FLAG_HIDDEN);
    label(page[3],"Individual device bonds can be forgotten from Devices. Tap any reset twice within five seconds to confirm.",&lv_font_montserrat_24,MUTED);
    const char *help[]={"Restore Tab5 as the only selected destination; keep devices.","Discard discovery results only; keep saved devices.","Disconnect and remove all Bluetooth bonds; preserve selection.","Remove saved devices and all Control preferences. Does not erase other firmware data or SD files."};
    for(unsigned j=0;j<4;j++) {
        reset_buttons[j]=button(page[3],reset_names[j],reset_click,(void *)(uintptr_t)j);
        label(page[3],help[j],&lv_font_montserrat_24,MUTED); enabled(reset_buttons[j],false);
    }
    button(page[3],"Manage individual devices",tab_click,(void *)1);
    ESP_LOGI("control_ui","Settings widgets complete");
    label(page[4],"Bluetooth pairing",&lv_font_montserrat_40,TEXT);
    pass_label=label(page[4],"Confirm or enter the code",&lv_font_montserrat_32,TEXT);
    pass_entry=label(page[4],"",&lv_font_montserrat_40,TEXT);
    keypad=container(page[4],false,BG);
    for(unsigned j=0;j<4;j++) {
        lv_obj_t *row=container(keypad,true,BG);
        for(unsigned k=0;k<3;k++) {
            unsigned i=j*3+k; char txt[8];
            if(i<9) snprintf(txt,sizeof txt,"%u",i+1); else snprintf(txt,sizeof txt,"%s",i==9?"Del":i==10?"0":"OK");
            unsigned value=i<9?i+1:i==9?10:i==10?0:11;
            lv_obj_t *b=button(row,txt,digit,(void *)(uintptr_t)value); lv_obj_set_width(b,0); lv_obj_set_flex_grow(b,1);
        }
    }
    confirm_row=container(page[4],true,BG);
    lv_obj_t *yes=button(confirm_row,"Yes, matches",confirm,(void *)1); lv_obj_set_width(yes,0); lv_obj_set_flex_grow(yes,1);
    lv_obj_t *no=button(confirm_row,"No",confirm,NULL); lv_obj_set_width(no,0); lv_obj_set_flex_grow(no,1);
    pass_cancel=button(page[4],"Cancel pairing",cancel,NULL); (void)pass_cancel;
    show_page(0);
    pointer=lv_indev_create(); lv_indev_set_type(pointer,LV_INDEV_TYPE_POINTER); lv_indev_set_read_cb(pointer,pointer_read);
    lv_obj_t *cursor=lv_obj_create(lv_layer_top()); lv_obj_set_size(cursor,18,18);
    lv_obj_set_style_radius(cursor,LV_RADIUS_CIRCLE,0); paint(cursor,AMBER);
    lv_obj_remove_flag(cursor,LV_OBJ_FLAG_CLICKABLE); lv_indev_set_cursor(pointer,cursor);
    keyboard=lv_indev_create(); lv_indev_set_type(keyboard,LV_INDEV_TYPE_KEYPAD); lv_indev_set_read_cb(keyboard,keyboard_read);
    lv_indev_set_group(keyboard,group);
    lv_timer_create(refresh,30,NULL);
    bsp_display_unlock(); ESP_LOGI("control_ui","Control dashboard created"); return true;
}

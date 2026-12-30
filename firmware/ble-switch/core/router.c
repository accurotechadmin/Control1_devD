#include "router.h"
#include <string.h>
static void send(router_t *r, unsigned i, output_kind_t k, const uint8_t *p, size_t n) {
    if (r->emit) r->emit(r->ctx,i,k,p,n);
}
static void release(router_t *r, unsigned i) {
    const uint8_t k[8]={0}, m[4]={0};
    send(r,i,OUT_KEYBOARD,k,8); send(r,i,OUT_MOUSE,m,4);
    memset(r->last_keys[i],0,8); r->last_buttons[i]=0;
}
void router_init(router_t *r, route_emit_t fn, void *ctx) {
    memset(r,0,sizeof *r); r->selected=1; r->ready=1; r->channels[0]=r->channels[1]=1; r->emit=fn; r->ctx=ctx;
}
static void transition(router_t *r, unsigned selected, unsigned keys, unsigned mouse) {
    unsigned masks[2]={keys & ROUTE_ALL,mouse & ROUTE_ALL};
    for(unsigned k=0;k<2;k++) {
        unsigned old=r->selected & r->channels[k], next=selected & masks[k];
        for(unsigned i=0;i<ROUTE_COUNT;i++) {
            unsigned bit=1u<<i;
            if(!((old^next)&bit)) continue;
            const uint8_t zero[8]={0};
            send(r,i,(output_kind_t)k,zero,k==OUT_KEYBOARD?8:4);
            if(k==OUT_KEYBOARD) {
                memset(r->last_keys[i],0,8);
                bool held=r->keys[0]!=0;
                for(unsigned j=2;j<8;j++) held |= r->keys[j]!=0;
                r->block_keys[i]=held;
            } else { r->last_buttons[i]=0; r->block_buttons[i]=r->buttons!=0; }
        }
        r->channels[k]=masks[k];
    }
    r->selected=selected & ROUTE_ALL; r->ready=masks[0]|masks[1];
}
void router_select(router_t *r,unsigned mask) { transition(r,mask,r->channels[0],r->channels[1]); }
void router_ready(router_t *r,unsigned mask) { transition(r,r->selected,mask,mask); }
void router_channels(router_t *r,unsigned keyboard,unsigned mouse) { transition(r,r->selected,keyboard,mouse); }
static int8_t clip(int32_t x) { return x>127?127:x< -127?-127:(int8_t)x; }
void router_input(router_t *r,const hid_event_t *e) {
    if(e->keyboard) {
        memset(r->keys,0,8); r->keys[0]=e->modifiers;
        if(e->key_count>6) memset(r->keys+2,1,6);
        else memcpy(r->keys+2,e->keys,e->key_count);
    }
    if(e->mouse && e->buttons_present) r->buttons=e->buttons & 7;
    bool keys_held=r->keys[0]!=0;
    for(unsigned j=2;j<8;j++) keys_held |= r->keys[j]!=0;
    for(unsigned i=0;i<ROUTE_COUNT;i++) {
        if(!(r->selected & r->ready & (1u<<i))) continue;
        if(e->keyboard && (r->channels[OUT_KEYBOARD] & (1u<<i))) {
            if(r->block_keys[i]) { if(!keys_held) r->block_keys[i]=false; }
            else if(memcmp(r->last_keys[i],r->keys,8)) {
                send(r,i,OUT_KEYBOARD,r->keys,8); memcpy(r->last_keys[i],r->keys,8);
            }
        }
        if(e->mouse && (r->channels[OUT_MOUSE] & (1u<<i))) {
            if(r->block_buttons[i] && !r->buttons) r->block_buttons[i]=false;
            uint8_t buttons=r->block_buttons[i]?0:r->buttons;
            int32_t x=e->x,y=e->y,w=e->wheel;
            /* Bound work for malformed descriptors or extreme reports. */
            for(unsigned n=0;n<32 && (x || y || w || buttons!=r->last_buttons[i]);n++) {
                int8_t dx=clip(x),dy=clip(y),dw=clip(w);
                uint8_t m[]={buttons,(uint8_t)dx,(uint8_t)dy,(uint8_t)dw};
                send(r,i,OUT_MOUSE,m,4); r->last_buttons[i]=buttons;
                x-=dx; y-=dy; w-=dw;
            }
        }
    }
}
void router_reset_input(router_t *r) {
    for(unsigned i=0;i<ROUTE_COUNT;i++) if(r->selected & r->ready & (1u<<i)) release(r,i);
    memset(r->keys,0,8); r->buttons=0;
    memset(r->block_keys,0,sizeof r->block_keys); memset(r->block_buttons,0,sizeof r->block_buttons);
}

void router_reset_kind(router_t *r, output_kind_t kind) {
    if(kind==OUT_KEYBOARD) {
        memset(r->keys,0,sizeof r->keys);
        memset(r->block_keys,0,sizeof r->block_keys);
    } else {
        r->buttons=0;
        memset(r->block_buttons,0,sizeof r->block_buttons);
    }
    for(unsigned i=0;i<ROUTE_COUNT;i++) if(r->selected & r->ready & (1u<<i)) {
        const uint8_t zero[8]={0};
        send(r,i,kind,zero,kind==OUT_KEYBOARD?8:4);
        if(kind==OUT_KEYBOARD) memset(r->last_keys[i],0,8);
        else r->last_buttons[i]=0;
    }
}

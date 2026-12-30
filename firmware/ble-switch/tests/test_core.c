#include "../core/router.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned calls[3][2];
static uint8_t last[3][8];
static void emit(void *ctx,unsigned d,output_kind_t k,const uint8_t *p,size_t n) {
    (void)ctx; assert(d<3 && n<=8); calls[d][k]++; memset(last[d],0,8); memcpy(last[d],p,n);
}
int main(void) {
    const uint8_t keyboard[]={0x05,1,0x09,6,0xa1,1,0x05,7,0x19,0xe0,0x29,0xe7,0x15,0,0x25,1,0x75,1,0x95,8,0x81,2,0x75,8,0x95,1,0x81,1,0x19,0,0x29,0x65,0x15,0,0x25,0x65,0x75,8,0x95,6,0x81,0,0xc0};
    hid_map_t map; hid_event_t e;
    assert(hid_parse(&map,keyboard,sizeof keyboard));
    uint8_t key[]={2,0,4,0,0,0,0,0};
    assert(hid_decode(&map,0,key,8,&e) && e.keyboard && e.modifiers==2 && e.key_count==1 && e.keys[0]==4);
    assert(!hid_decode(&map,0,key,2,&e));
    assert(hid_decode(&map,0,key,8,&e));
    router_t r; router_init(&r,emit,NULL); router_ready(&r,7);
    router_select(&r,2); router_input(&r,&e); assert(last[1][0]==2 && last[1][2]==4);
    router_select(&r,6); assert(last[2][0]==0 && last[2][2]==0);
    router_input(&r,&e); assert(last[2][2]==0);
    memset(&e,0,sizeof e); e.keyboard=true; router_input(&r,&e);
    e.modifiers=1; e.keys[0]=5; e.key_count=1; router_input(&r,&e);
    assert(last[1][2]==5 && last[2][2]==5);
    router_select(&r,2); assert(last[2][0]==0 && last[2][2]==0);
    router_ready(&r,1); router_ready(&r,7); router_input(&r,&e);
    assert(last[1][2]==0);
    router_reset_input(&r);
    const uint8_t mouse[]={0x05,1,0x09,2,0xa1,1,0x85,2,0x09,1,0xa1,0,
      0x05,9,0x19,1,0x29,3,0x15,0,0x25,1,0x75,1,0x95,3,0x81,2,
      0x75,5,0x95,1,0x81,1,0x05,1,0x09,0x30,0x09,0x31,0x09,0x38,
      0x15,0x81,0x25,0x7f,0x75,8,0x95,3,0x81,6,0xc0,0xc0};
    assert(hid_parse(&map,mouse,sizeof mouse));
    const uint8_t motion[]={1,0xfe,3,0xff};
    assert(hid_decode(&map,2,motion,sizeof motion,&e));
    assert(e.mouse && e.buttons==1 && e.x==-2 && e.y==3 && e.wheel==-1);
    assert(!hid_decode(&map,1,motion,sizeof motion,&e));
    assert(!hid_parse(&map,(const uint8_t[]){0xfe,0,0},3));
    assert(!hid_parse(&map,(const uint8_t[]){0x75},1));
    /* Wheel-only reports must preserve an already-held mouse button. */
    router_init(&r,emit,NULL);
    router_select(&r,7); router_ready(&r,7);
    hid_event_t press={.mouse=true,.buttons_present=true,.buttons=1};
    router_input(&r,&press);
    hid_event_t scroll={.mouse=true,.wheel=1}; router_input(&r,&scroll);
    assert(r.buttons==1 && last[2][0]==1);
    router_reset_kind(&r,OUT_KEYBOARD);
    assert(r.buttons==1);
    router_reset_kind(&r,OUT_MOUSE);
    assert(r.buttons==0 && last[2][0]==0);
    assert(hid_parse(&map,keyboard,sizeof keyboard));
    uint8_t rollover[]={0,0,1,1,1,1,1,1};
    assert(!hid_decode(&map,0,rollover,sizeof rollover,&e));
    /* Keyboard and mouse CCC subscriptions are independent per host. */
    router_init(&r,emit,NULL); router_select(&r,7); router_channels(&r,3,5);
    memset(calls,0,sizeof calls);
    hid_event_t ke={.keyboard=true,.keys={4},.key_count=1};
    router_input(&r,&ke); router_input(&r,&press);
    assert(calls[1][0]==1 && calls[1][1]==0 && calls[2][0]==0 && calls[2][1]==1);
    router_channels(&r,7,5); router_input(&r,&ke);
    assert(last[2][2]==0); /* no held key on newly subscribed host */
    puts("core tests passed"); return 0;
}

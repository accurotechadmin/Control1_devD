#include "hids.h"
#include "host/ble_hs.h"
#include "host/ble_gatt.h"
#include "services/gap/ble_svc_gap.h"
#include "os/os_mbuf.h"
#include <string.h>
/* Report IDs appear in the report map and Report Reference descriptors,
 * and are omitted from the characteristic values. */
static const uint8_t map[] = {
  0x05,0x01,0x09,0x06,0xa1,0x01,0x85,0x01,
  0x05,0x07,0x19,0xe0,0x29,0xe7,0x15,0x00,0x25,0x01,
  0x75,0x01,0x95,0x08,0x81,0x02,0x75,0x08,0x95,0x01,0x81,0x01,
  0x05,0x08,0x19,0x01,0x29,0x05,0x75,0x01,0x95,0x05,0x91,0x02,
  0x75,0x03,0x95,0x01,0x91,0x01,
  0x05,0x07,0x19,0x00,0x29,0x65,0x15,0x00,0x25,0x65,
  0x75,0x08,0x95,0x06,0x81,0x00,0xc0,
  0x05,0x01,0x09,0x02,0xa1,0x01,0x85,0x02,0x09,0x01,0xa1,0x00,
  0x05,0x09,0x19,0x01,0x29,0x03,0x15,0x00,0x25,0x01,
  0x75,0x01,0x95,0x03,0x81,0x02,0x75,0x05,0x95,0x01,0x81,0x01,
  0x05,0x01,0x09,0x30,0x09,0x31,0x09,0x38,0x15,0x81,0x25,0x7f,
  0x75,0x08,0x95,0x03,0x81,0x06,0xc0,0xc0
};
static const uint8_t info[]={0x11,0x01,0x00,0x02};
static const uint8_t pnp[]={0x01,0xe5,0x02,0x01,0x00,0x00,0x01};
static uint8_t refs[3][2]={{1,1},{2,1},{1,2}};
static uint16_t handles[2];
static int access_cb(uint16_t conn,uint16_t attr,struct ble_gatt_access_ctxt *c,void *arg) {
    (void)conn; (void)attr;
    const uint8_t *p=NULL; size_t n=0;
    switch((uintptr_t)arg) {
    case 1: p=info; n=sizeof info; break;
    case 2: p=map; n=sizeof map; break;
    case 3: if(c->op!=BLE_GATT_ACCESS_OP_WRITE_CHR) return BLE_ATT_ERR_WRITE_NOT_PERMITTED;
            return OS_MBUF_PKTLEN(c->om)==1?0:BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;
    case 5: return c->op==BLE_GATT_ACCESS_OP_WRITE_CHR ? 0 : (os_mbuf_append(c->om,(uint8_t[8]){0},8)==0?0:BLE_ATT_ERR_INSUFFICIENT_RES);
    case 8: return c->op==BLE_GATT_ACCESS_OP_WRITE_CHR ? (OS_MBUF_PKTLEN(c->om)==1?0:BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN) : (os_mbuf_append(c->om,(uint8_t[1]){0},1)==0?0:BLE_ATT_ERR_INSUFFICIENT_RES);
    case 7: return os_mbuf_append(c->om,(uint8_t[4]){0},4)==0?0:BLE_ATT_ERR_INSUFFICIENT_RES;
    case 6: p=pnp; n=sizeof pnp; break;
    default: return BLE_ATT_ERR_UNLIKELY;
    }
    return os_mbuf_append(c->om,p,n)==0?0:BLE_ATT_ERR_INSUFFICIENT_RES;
}
static int ref_cb(uint16_t c,uint16_t a,struct ble_gatt_access_ctxt *ct,void *arg) {
    (void)c; (void)a; return os_mbuf_append(ct->om,arg,2)==0?0:BLE_ATT_ERR_INSUFFICIENT_RES;
}
#define U(x) BLE_UUID16_DECLARE(x)
#define CH(id,fl,ctxval) { .uuid=U(id), .access_cb=access_cb, .arg=(void *)(uintptr_t)(ctxval), .flags=(fl) }
static struct ble_gatt_dsc_def key_ref[]={
    {.uuid=U(0x2908),.att_flags=BLE_ATT_F_READ,.access_cb=ref_cb,.arg=refs[0]}, {0}};
static struct ble_gatt_dsc_def mouse_ref[]={
    {.uuid=U(0x2908),.att_flags=BLE_ATT_F_READ,.access_cb=ref_cb,.arg=refs[1]}, {0}};
static struct ble_gatt_dsc_def led_ref[]={
    {.uuid=U(0x2908),.att_flags=BLE_ATT_F_READ,.access_cb=ref_cb,.arg=refs[2]}, {0}};
static const struct ble_gatt_chr_def chars[]={
    CH(0x2a4a,BLE_GATT_CHR_F_READ,1),
    CH(0x2a4b,BLE_GATT_CHR_F_READ,2),
    CH(0x2a4c,BLE_GATT_CHR_F_WRITE_NO_RSP,3),
    {.uuid=U(0x2a4d),.access_cb=access_cb,.arg=(void *)5,
     .flags=BLE_GATT_CHR_F_READ|BLE_GATT_CHR_F_READ_ENC|BLE_GATT_CHR_F_NOTIFY,.val_handle=&handles[0],.descriptors=key_ref},
    {.uuid=U(0x2a4d),.access_cb=access_cb,.arg=(void *)8,
     .flags=BLE_GATT_CHR_F_READ|BLE_GATT_CHR_F_READ_ENC|BLE_GATT_CHR_F_WRITE_ENC|BLE_GATT_CHR_F_WRITE|BLE_GATT_CHR_F_WRITE_NO_RSP,.descriptors=led_ref},
    {.uuid=U(0x2a4d),.access_cb=access_cb,.arg=(void *)7,
     .flags=BLE_GATT_CHR_F_READ|BLE_GATT_CHR_F_READ_ENC|BLE_GATT_CHR_F_NOTIFY,.val_handle=&handles[1],.descriptors=mouse_ref},
    {0}
};
static const struct ble_gatt_chr_def dis[]={ CH(0x2a50,BLE_GATT_CHR_F_READ,6), {0} };
static const struct ble_gatt_svc_def services[]={
    {.type=BLE_GATT_SVC_TYPE_PRIMARY,.uuid=U(0x1812),.characteristics=chars},
    {.type=BLE_GATT_SVC_TYPE_PRIMARY,.uuid=U(0x180a),.characteristics=dis}, {0}};
int hids_init(void) {
    int rc=ble_gatts_count_cfg(services);
    return rc?rc:ble_gatts_add_svcs(services);
}
bool hids_subscription(uint16_t attr,bool notify,unsigned *kind) {
    (void)notify;
    for(unsigned i=0;i<2;i++) if(handles[i]==attr) { *kind=i; return true; }
    return false;
}
int hids_send(uint16_t conn,output_kind_t k,const uint8_t *data,size_t n) {
    struct os_mbuf *om=ble_hs_mbuf_from_flat(data,n);
    return om?ble_gatts_notify_custom(conn,handles[k==OUT_KEYBOARD?0:1],om):BLE_HS_ENOMEM;
}

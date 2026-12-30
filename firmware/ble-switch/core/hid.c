#include "hid.h"
#include <string.h>
#include <limits.h>

typedef struct { uint32_t page, size, count, id; int32_t min; } global_t;
static int32_t signed_value(uint32_t v, unsigned bits) {
    if (!bits) return 0;
    if (bits >= 32) return (int32_t)v;
    return (int32_t)((v ^ (1u << (bits - 1))) - (1u << (bits - 1)));
}
static hid_kind_t kind_for(uint32_t page, uint32_t usage) {
    if (page == 7) return HID_KEY;
    if (page == 9 && usage >= 1 && usage <= 8) return HID_BUTTON;
    if (page == 1 && usage == 0x30) return HID_X;
    if (page == 1 && usage == 0x31) return HID_Y;
    if (page == 1 && usage == 0x38) return HID_WHEEL;
    return HID_IGNORE;
}
bool hid_parse(hid_map_t *m, const uint8_t *d, size_t n) {
    if (!m || !d) return false;
    memset(m, 0, sizeof *m);
    global_t g = {0}, stack[4];
    unsigned depth = 0;
    uint16_t offsets[256] = {0};
    uint32_t usages[64], umin = 0, umax = 0;
    size_t nu = 0;
    for (size_t p = 0; p < n;) {
        uint8_t b = d[p++];
        if (b == 0xfe) return false;
        unsigned sz = b & 3; if (sz == 3) sz = 4;
        if (sz > n - p) return false;
        uint32_t v = 0;
        for (unsigned j = 0; j < sz; ++j) v |= (uint32_t)d[p++] << (8*j);
        unsigned type = (b >> 2) & 3, tag = b >> 4;
        if (type == 1) {
            switch (tag) {
            case 0: g.page = v; break;
            case 1: g.min = signed_value(v, sz*8); break;
            case 7: g.size = v; break;
            case 8: if (!v || v > 255) return false; g.id = v; m->has_ids = true; break;
            case 9: g.count = v; break;
            case 10: if (depth == 4) return false; stack[depth++] = g; break;
            case 11: if (!depth) return false; g = stack[--depth]; break;
            default: break;
            }
        } else if (type == 2) {
            if (tag == 0) { if (nu == 64) return false; usages[nu++] = v; }
            else if (tag == 1) umin = v;
            else if (tag == 2) umax = v;
        } else if (type == 0) {
            if (tag == 8) {
                if (!g.size || g.size > 32 || !g.count || g.count > 512 ||
                    g.size*g.count > 4096 || offsets[g.id]+g.size*g.count > 4096) return false;
                for (uint32_t i = 0; i < g.count; ++i) {
                    uint32_t u = nu ? usages[i < nu ? i : nu-1] :
                        (umin && umin+i <= umax ? umin+i : 0);
                    uint32_t page = u > 0xffff ? u >> 16 : g.page;
                    u &= 0xffff;
                    bool array = !(v & 2);
                    hid_kind_t k = kind_for(page, u);
                    if (array && g.page == 7) k = HID_KEY;
                    if (!(v & 1) && k != HID_IGNORE &&
                        ((k != HID_X && k != HID_Y && k != HID_WHEEL) || (v & 4))) {
                        if (m->count == HID_FIELDS) return false;
                        m->fields[m->count++] = (hid_field_t){k,(uint16_t)u,
                            (uint16_t)(offsets[g.id]+i*g.size),(uint8_t)g.size,
                            (uint8_t)g.id,g.min,array,(v & 4)!=0};
                    }
                }
                offsets[g.id] += g.size*g.count;
            }
            nu = 0; umin = umax = 0;
        }
    }
    return m->count != 0 && depth == 0;
}
bool hid_decode(const hid_map_t *m, uint8_t id, const uint8_t *data,
                size_t n, hid_event_t *e) {
    if (!m || !data || !e || n > 512 || (m->has_ids && !id)) return false;
    memset(e, 0, sizeof *e);
    bool found = false;
    for (size_t i=0; i<m->count; ++i) {
        const hid_field_t *f = &m->fields[i];
        if (f->report != id) continue;
        if ((size_t)f->offset + f->size > n*8) return false;
        found = true;
        uint32_t v=0;
        for (unsigned b=0; b<f->size; ++b)
            v |= (uint32_t)((data[(f->offset+b)/8] >> ((f->offset+b)%8)) & 1) << b;
        int32_t s = f->minimum < 0 ? signed_value(v, f->size) : (int32_t)v;
        switch (f->kind) {
        case HID_KEY: {
            e->keyboard = true;
            uint32_t key = f->array ? v : f->usage;
            if (f->array && key >= 1 && key <= 3) return false; /* Preserve held state on HID rollover/error. */
            if ((!f->array && !v) || key < 4 || key > 255) break;
            if (key >= 0xe0 && key <= 0xe7) e->modifiers |= 1u << (key-0xe0);
            else {
                bool exists=false;
                for (unsigned j=0; j<e->key_count; ++j) if (e->keys[j]==key) exists=true;
                if (!exists && e->key_count < HID_KEYS) e->keys[e->key_count++]=(uint8_t)key;
                else if (!exists) return false;
            }
            break;
        }
        case HID_BUTTON: e->mouse=true; e->buttons_present=true; if (v) e->buttons |= 1u << (f->usage-1); break;
        case HID_X: e->mouse=true; e->x=s; break;
        case HID_Y: e->mouse=true; e->y=s; break;
        case HID_WHEEL: e->mouse=true; e->wheel=s; break;
        default: break;
        }
    }
    return found;
}

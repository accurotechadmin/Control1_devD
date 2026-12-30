#pragma once
#include "hid.h"
#define ROUTE_COUNT 3
#define ROUTE_ALL ((1u << ROUTE_COUNT)-1)
typedef enum { OUT_KEYBOARD, OUT_MOUSE } output_kind_t;
typedef void (*route_emit_t)(void *ctx, unsigned destination, output_kind_t kind,
                             const uint8_t *data, size_t len);
typedef struct {
    unsigned selected, ready, channels[2];
    bool block_keys[ROUTE_COUNT], block_buttons[ROUTE_COUNT];
    uint8_t last_keys[ROUTE_COUNT][8], last_buttons[ROUTE_COUNT];
    uint8_t keys[8], buttons;
    route_emit_t emit;
    void *ctx;
} router_t;
void router_init(router_t *, route_emit_t, void *);
void router_select(router_t *, unsigned mask);
void router_ready(router_t *, unsigned mask);
void router_channels(router_t *, unsigned keyboard, unsigned mouse);
void router_input(router_t *, const hid_event_t *);
void router_reset_input(router_t *);
void router_reset_kind(router_t *, output_kind_t kind);

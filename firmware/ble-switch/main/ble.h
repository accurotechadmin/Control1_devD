#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "router.h"
#define SCAN_MAX 16
typedef enum { CMD_SCAN_START, CMD_SCAN_STOP, CMD_TOGGLE_INPUT_PAUSE, CMD_TOGGLE_OUTPUT_PAUSE, CMD_TOGGLE_PEER_PAUSE, CMD_REFRESH_PEER, CMD_TOGGLE_ROUTE, CMD_PAIR_INPUT, CMD_ENROLL_OUTPUT, CMD_SELECT,
               CMD_FORGET, CMD_PASSKEY, CMD_CONFIRM, CMD_CANCEL, CMD_RESET_SELECTION, CMD_FORGET_ALL, CMD_RESET_ALL, CMD_CLEAR_SCAN } command_kind_t;
typedef struct { command_kind_t kind; unsigned a, b; } command_t;
typedef struct { char name[32]; int8_t rssi; bool hid; uint32_t id; } scan_item_t;
typedef struct {
    unsigned selected, ready, input_connected, output_connected, scan_count, saved;
    bool input_paused, ble_ready, scanning, scan_pending, pairing, passkey_pending, confirm_pending, display_passkey;
    uint32_t passkey;
    scan_item_t scan[SCAN_MAX];
    char status[64];
    char diagnostic[256];
    char links[1024];
    unsigned active_links, keyboard_ready, mouse_ready, linked, paused, reconnecting;
} switch_state_t;
/* Commands are processed on the BLE host task. Snapshots contain no input data. */
bool switch_command(command_t cmd);
bool switch_snapshot(switch_state_t *state);
bool switch_local_input(output_kind_t *kind, uint8_t data[8], size_t *len);
void switch_ble_start(void);

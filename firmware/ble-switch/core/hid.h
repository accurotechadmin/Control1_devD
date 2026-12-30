#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define HID_FIELDS 128
#define HID_REPORTS 16
#define HID_KEYS 32

typedef enum { HID_IGNORE, HID_KEY, HID_BUTTON, HID_X, HID_Y, HID_WHEEL } hid_kind_t;
typedef struct {
    hid_kind_t kind;
    uint16_t usage;
    uint16_t offset;
    uint8_t size, report;
    int32_t minimum;
    bool array, relative;
} hid_field_t;
typedef struct {
    hid_field_t fields[HID_FIELDS];
    size_t count;
    bool has_ids;
} hid_map_t;
typedef struct {
    uint8_t modifiers, keys[HID_KEYS], key_count, buttons;
    int32_t x, y, wheel;
    bool keyboard, mouse, buttons_present;
} hid_event_t;
/* Bounded parser for keyboard and relative mouse input reports. */
bool hid_parse(hid_map_t *map, const uint8_t *descriptor, size_t length);
bool hid_decode(const hid_map_t *map, uint8_t report_id, const uint8_t *data,
                size_t length, hid_event_t *event);

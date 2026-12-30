#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "router.h"
int hids_init(void);
int hids_send(uint16_t conn, output_kind_t kind, const uint8_t *data, size_t len);
bool hids_subscription(uint16_t attr, bool notify, unsigned *kind);

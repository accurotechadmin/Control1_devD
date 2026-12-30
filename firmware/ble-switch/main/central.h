#pragma once
#include <stdint.h>
#include "hid.h"
typedef void (*central_input_fn)(uint16_t conn, const hid_event_t *);
typedef void (*central_result_fn)(uint16_t conn, bool ready);
void central_init(central_input_fn input, central_result_fn result);
void central_start(uint16_t conn, bool keyboard);
void central_notify(uint16_t conn,uint16_t handle,const uint8_t *data,size_t len);
void central_close(uint16_t conn);

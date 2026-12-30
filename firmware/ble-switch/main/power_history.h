#pragma once
#include "battery.h"
#include <stddef.h>
void power_history_init(void);
void power_history_sample(battery_status_t sample);
void power_history_request_reset(void);
void power_history_format(char *out, size_t size);

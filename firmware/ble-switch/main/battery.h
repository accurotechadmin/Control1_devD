#pragma once
#include <stdbool.h>
typedef struct {
    bool valid, percent_valid, charge_known, charging;
    unsigned mv, percent;
    int current_ma;
} battery_status_t;
void battery_start(void);
battery_status_t battery_status(void);

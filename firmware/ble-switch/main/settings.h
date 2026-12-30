#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"
typedef enum { OPT_BRIGHT, OPT_ROUTE, OPT_RADIO, OPT_KEY_RECONNECT, OPT_MOUSE_RECONNECT,
    OPT_INPUT_PAUSE, OPT_SCAN_SEC, OPT_PAIR_SEC, OPT_RETRY_SEC, OPT_ADV_MS,
    OPT_CONN_MS, OPT_TX_MS, OPT_COUNT } option_t;
extern const char *const option_names[OPT_COUNT];
extern const unsigned option_min[OPT_COUNT],option_max[OPT_COUNT],option_step[OPT_COUNT];
extern unsigned options[OPT_COUNT];
void settings_init(void);
bool settings_found(void);
bool settings_save(void);
void settings_save_route(unsigned route);
void settings_reset_defaults(void);
bool settings_clear(void);
bool settings_clear_bonds_pending(void);
esp_err_t settings_sd_acquire(void);
void settings_sd_release(void);
esp_err_t settings_charge_enable(void);

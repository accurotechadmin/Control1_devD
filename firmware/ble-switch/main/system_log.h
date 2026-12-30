#pragma once
#include <stdbool.h>
#include <stddef.h>
void system_log_init(void);
void system_log_add(const char *level,const char *component,const char *fmt,...);
void system_log_clear(void);
void system_log_text(char *out,size_t len);
void system_log_export(void);
void system_log_export_status(char *out,size_t len);

#ifndef UTILS_H
#define UTILS_H

#include "common.h"

void clear_input_buffer(void);
void trim_whitespace(char *str);

bool safe_read_string(const char *prompt, char *buffer, size_t size);
bool safe_read_int(const char *prompt, int *value);
bool safe_read_float(const char *prompt, float *value);

void get_current_date(char *dest);
void print_banner(const char *title);
void pause_console(void);

#endif
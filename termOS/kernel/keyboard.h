// kernel/keyboard.h
#pragma once
#include <stddef.h>
#include <stdint.h>

void kb_init(void);
int  kb_read_char(char* out);     // returns 1 if a character was read
int  kb_read_line(char* buf, size_t max); // blocks until Enter; returns length
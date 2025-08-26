// kernel/vga.h
#pragma once
#include <stdint.h>
#include <stddef.h>

extern size_t terminal_row;
extern size_t terminal_column;

void vga_init(void);
void vga_clear(void);
void vga_putc(char c);
void vga_write(const char* s);
void vga_set_color(uint8_t fg, uint8_t bg);
void vga_move_cursor(size_t row, size_t col);
int  vga_get_col(void);
int  vga_get_row(void);
void vga_backspace(void);
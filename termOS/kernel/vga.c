// kernel/vga.c
#include "vga.h"
#include "io.h"
#include <stddef.h>
#include "ports.h"

#define VGA_COLS 80
#define VGA_ROWS 25
#define VGA_WIDTH 80

static uint16_t* vga_buffer = (uint16_t*)0xB8000;
size_t terminal_row;
size_t terminal_column;
static volatile uint16_t* const VGA = (uint16_t*)0xB8000;
static int row = 0, col = 0;
static uint8_t color = 0x07; // light grey on black

static inline uint16_t make_vga(char c) { return (uint16_t)c | ((uint16_t)color << 8); }

static void scroll_if_needed(void) {
    if (row < VGA_ROWS) return;
    // scroll up by 1
    for (int r = 1; r < VGA_ROWS; ++r)
        for (int c = 0; c < VGA_COLS; ++c)
            VGA[(r-1)*VGA_COLS + c] = VGA[r*VGA_COLS + c];
    // clear last row
    for (int c = 0; c < VGA_COLS; ++c) VGA[(VGA_ROWS-1)*VGA_COLS + c] = (' ' | ((uint16_t)color << 8));
    row = VGA_ROWS - 1;
}

void vga_move_cursor(size_t row, size_t col) {
    uint16_t pos = row * VGA_WIDTH + col;
    outb(0x3D4, 0x0F);
    outb(0x3D5, (uint8_t)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void vga_init(void) {
    vga_clear();
}

void vga_clear(void) {
    for (int i = 0; i < VGA_COLS*VGA_ROWS; ++i) VGA[i] = (' ' | ((uint16_t)color<<8));
    row = col = 0;
    vga_move_cursor(terminal_row, terminal_column);
}

void vga_putc(char c) {
    if (c == '\n') { col = 0; row++; scroll_if_needed(); vga_move_cursor(terminal_row, terminal_column); return; }
    if (c == '\r') { col = 0; vga_move_cursor(terminal_row, terminal_column); return; }
    if (c == '\t') { int to = 4 - (col % 4); while (to--) vga_putc(' '); return; }
    if (c >= ' ') {
        VGA[row*VGA_COLS + col] = make_vga(c);
        if (++col >= VGA_COLS) { col = 0; row++; scroll_if_needed(); }
        vga_move_cursor(terminal_row, terminal_column);
    }
}

void vga_write(const char* s) { for (; *s; ++s) vga_putc(*s); }

void vga_set_color(uint8_t fg, uint8_t bg) { color = (bg<<4) | (fg & 0x0F); }

int vga_get_col(void) { return col; }
int vga_get_row(void) { return row; }

void vga_backspace(void) {
    if (col > 0) {
        col--;
        VGA[row*VGA_COLS + col] = (' ' | ((uint16_t)color<<8));
        vga_move_cursor(terminal_row, terminal_column);
    }
}

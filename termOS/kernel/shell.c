// kernel/shell.c
#include "vga.h"
#include "keyboard.h"
#include <stdint.h>
#include <stddef.h>
#include "vga.h" 
#include "quit.h"


volatile int running = 1;

static void print_help(void) {
    vga_write("Built-ins:\n");
    vga_write("  help      - show this help\n");
    vga_write("  echo ...  - print text\n");
    vga_write("  clear     - clear the screen\n");
    vga_write("  color fg bg - set VGA color (0..15)\n");
    vga_write("  reboot    - (QEMU) request reset if supported\n");
}

static void do_reboot(void) {
    // Try keyboard controller pulse (works in QEMU sometimes)
    // 0x64 command 0xFE = CPU reset
    extern void outb(uint16_t, uint8_t);
    outb(0x64, 0xFE);
}

static int parse_int(const char* s) {
    int v = 0; while (*s >= '0' && *s <= '9') { v = v*10 + (*s - '0'); s++; } return v;
}

void shell_run(void) {
    char line[256];
    vga_write("termOS ready. Type 'help'.\n");
    vga_move_cursor(terminal_row, terminal_column);


    while (running) {
        vga_write("> ");
        int n = kb_read_line(line, sizeof(line));
        vga_move_cursor(terminal_row, terminal_column);
        if (n <= 0) continue;

        // trim trailing spaces
        while (n && (line[n-1]==' ' || line[n-1]=='\t')) line[--n]=0;

        // command dispatch
        if (n==0) continue;
        if      (!__builtin_strcmp(line, "help"))  { print_help(); vga_move_cursor(terminal_row, terminal_column);}
        else if (!__builtin_strcmp(line, "clear")) { vga_clear(); vga_move_cursor(terminal_row, terminal_column);}
        else if (!__builtin_strncmp(line, "echo ", 5)) { vga_write(line+5); vga_putc('\n'); vga_move_cursor(terminal_row, terminal_column);}
        else if (!__builtin_strcmp(line, "reboot")) { vga_write("Rebooting...\n"); do_reboot(); vga_move_cursor(terminal_row, terminal_column);}
        else if (!__builtin_strncmp(line, "color ", 6)) {
            int fg = 7, bg = 0;
            const char* p = line + 6;
            while (*p==' ') p++;
            fg = parse_int(p);
            while (*p && *p!=' ') p++;
            while (*p==' ') p++;
            if (*p) bg = parse_int(p);
            if (fg<0||fg>15||bg<0||bg>15) vga_write("Color out of range 0..15\n");
            else vga_set_color((uint8_t)fg,(uint8_t)bg);
            vga_move_cursor(terminal_row, terminal_column);
        } else if (!__builtin_strcmp(line, "exit") || !__builtin_strcmp(line, "quit")){
            vga_write("Exiting shell...\n");
            kernel_quit();
            running = 0;
        } {
            vga_write("Unknown command. Type 'help'.\n");
            vga_move_cursor(terminal_row, terminal_column);
        }
    }
}
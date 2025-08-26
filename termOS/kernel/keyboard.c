// kernel/keyboard.c
#include "keyboard.h"
#include "io.h"
#include "vga.h"
#include <stddef.h>
#include <stdint.h>

#define PS2_STATUS 0x64
#define PS2_DATA   0x60

static int shift = 0, caps = 0;

static const char keymap[128] = {
/*0x00*/ 0,  27, '1','2','3','4','5','6','7','8','9','0','-','=',   '\b',
/*0x0F*/ '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',  0, // Ctrl
/*0x1D*/ 'a','s','d','f','g','h','j','k','l',';','\'','`',  0,      '\\',
/*0x2B*/ 'z','x','c','v','b','n','m',',','.','/',  0,       '*',     0, ' ', // space
/*0x39*/ 0,0,0,0,0,0,0,0,0,0, // F1..F10 (unused)
0,0,0,0,0,0,0,0,0,0, // more
};

static const char keymap_shift[128] = {
/*0x00*/ 0,  27, '!','@','#','$','%','^','&','*','(',')','_','+',   '\b',
/*0x0F*/ '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n',  0,
/*0x1D*/ 'A','S','D','F','G','H','J','K','L',':','"','~',  0,       '|',
/*0x2B*/ 'Z','X','C','V','B','N','M','<','>','?',  0,      '*',     0, ' ',
/*0x39*/ 0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,
};

void kb_init(void) { shift = caps = 0; }

static int status_ready(void) {
    return (inb(PS2_STATUS) & 1) != 0;
}

static int translate_scancode(uint8_t sc, char* out) {
    // handle shifts/caps toggles
    if (sc == 0x2A || sc == 0x36) { shift = 1; return 0; }      // L/R Shift down
    if (sc == 0xAA || sc == 0xB6) { shift = 0; return 0; }      // L/R Shift up
    if (sc == 0x3A) { caps ^= 1; return 0; }                    // CapsLock
    if (sc & 0x80) { return 0; }                                // key release (ignore others)

    char ch = 0;
    if (shift) ch = keymap_shift[sc];
    else       ch = keymap[sc];

    // Apply caps only to letters if shift not pressed
    if (!shift && caps && ch >= 'a' && ch <= 'z') ch = ch - 'a' + 'A';

    if (ch) { *out = ch; return 1; }
    return 0;
}

int kb_read_char(char* out) {
    if (!status_ready()) return 0;
    uint8_t sc = inb(PS2_DATA);
    return translate_scancode(sc, out);
}

int kb_read_line(char* buf, size_t max) {
    size_t len = 0;
    for (;;) {
        // poll until a char arrives
        char ch = 0;
        while (!kb_read_char(&ch)) { /* spin */ }

        if (ch == '\n' || ch == '\r') {
            vga_putc('\n');
            buf[len] = 0;
            return (int)len;
        } else if (ch == '\b') { // backspace
            if (len > 0) { len--; vga_backspace(); }
        } else if (ch >= 32 && len + 1 < max) {
            buf[len++] = ch;
            vga_putc(ch);
        }
    }
}
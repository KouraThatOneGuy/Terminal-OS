// kernel/kernel.c
#include "vga.h"
#include "keyboard.h"

// tiny freestanding memset replacement (avoid libc)
static void *kmemset(void* dst, int val, unsigned long n) {
    unsigned char* d = (unsigned char*)dst;
    for (unsigned long i=0;i<n;i++) d[i]=(unsigned char)val;
    return dst;
}

extern void shell_run(void);

void kmain(void) {
    // If you later add .bss zeroing, do it here with kmemset on symbols.
    vga_init();
    vga_set_color(10, 0); // light green on black
    vga_write("Hello from termOS kernel\n");
    vga_set_color(7, 0);  // reset color

    kb_init();
    shell_run();          // never returns
}
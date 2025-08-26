#include "quit.h"
#include <stdint.h>

void kernel_quit(void) {
    for (;;){
        asm volatile ("hlt");
    }
}
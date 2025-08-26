; kernel/boot.s
section .multiboot
align 4
MBALIGN    equ 1<<0
MEMINFO    equ 1<<1
FLAGS      equ MBALIGN | MEMINFO
MAGIC      equ 0x1BADB002
CHECKSUM   equ -(MAGIC + FLAGS)

dd MAGIC
dd FLAGS
dd CHECKSUM

BITS 32
global start
extern kmain

section .text
start:
    ; simple stack
    mov esp, stack_top
    call kmain

.hang:
    cli
    hlt
    jmp .hang

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:
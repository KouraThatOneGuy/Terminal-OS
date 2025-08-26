ENTRY(start)

SECTIONS
{
  . = 1M; /* Load the kernel at the 1MB mark in memory */

  .text : {
    *(.multiboot)   /* Multiboot header */
    *(.text*)       /* Kernel code */
  }

  .rodata : {
    *(.rodata*)     /* Read-only data */
  }

  .data : {
    *(.data*)       /* Initialized data */
  }

  .bss : {
    *(.bss*)        /* Uninitialized data */
    *(COMMON)
  }
}

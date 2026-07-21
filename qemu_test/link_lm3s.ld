MEMORY
{
    FLASH (rx) : ORIGIN = 0x00000000, LENGTH = 256K
    SRAM (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}

_estack = ORIGIN(SRAM) + LENGTH(SRAM);

SECTIONS
{
    .isr_vector : { KEEP(*(.isr_vector)) } > FLASH
    .text : { *(.text) *(.text*) } > FLASH
    .rodata : { *(.rodata) *(.rodata*) } > FLASH
    _sidata = LOADADDR(.data);
    .data : AT(_sidata) { _sdata = .; *(.data) *(.data*) _edata = .; } > SRAM
    .bss : { _sbss = .; *(.bss) *(.bss*) *(COMMON) _ebss = .; } > SRAM
}

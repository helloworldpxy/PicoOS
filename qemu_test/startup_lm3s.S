    .syntax unified
    .cpu cortex-m3
    .thumb
    .global _start
    .section .isr_vector, "a"
    .word 0x20001000     @ SP
    .word _start + 1     @ Reset
    .rept 30
    .word 0
    .endr
    .section .text
_start:
    ldr r0, =0x20001000
    mov sp, r0
    bl main
hang: b hang

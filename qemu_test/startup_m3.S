    .syntax unified
    .cpu cortex-m3
    .thumb
    .section .isr_vector, "a"
    .word 0x20000400
    .word 0x00000081
    .rept 30
    .word 0
    .endr
    .section .text
    .thumb_func
    .global Reset_Handler
Reset_Handler:
    ldr r0, =0x20000400
    mov sp, r0
    bl main
hang: b hang

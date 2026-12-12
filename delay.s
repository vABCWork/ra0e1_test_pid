//
// Created by: Copilot (GitHub Copilot)
// Date: 2026-10-12
//
//  delay_ms(uint32_t milliseconds);
//

    .syntax unified
    .cpu cortex-m23
    .thumb

    .section .text.delay_ms, "ax", %progbits
    .global delay_ms
    .type delay_ms, %function
    .thumb_func
delay_ms:
    cmp     r0, #0
    beq     delay_done

delay_outer:
    ldr     r1, =10665
delay_inner:
    subs    r1, r1, #1
    bne     delay_inner
    subs    r0, r0, #1
    bne     delay_outer

delay_done:
    bx      lr
    .size delay_ms, . - delay_ms

//
//  delay_us(uint32_t microseconds);
//  Calibrated for ICLK = 32 MHz. Software delay; call/loop overhead affects
//  very short delays.
//
    .section .text.delay_us, "ax", %progbits
    .global delay_us
    .type delay_us, %function
    .thumb_func
delay_us:
    cmp     r0, #0
    beq     delay_us_done

delay_us_outer:
    movs    r1, #8
delay_us_inner:
    subs    r1, r1, #1
    bne     delay_us_inner
    nop
    nop
    subs    r0, r0, #1
    bne     delay_us_outer

delay_us_done:
    bx      lr
    .size delay_us, . - delay_us

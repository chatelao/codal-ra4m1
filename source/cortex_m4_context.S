    .syntax unified
    .cpu cortex-m4
    .thumb

/*
 * TCB layout (16 x 32-bit words):
 *   0..12: r0..r12
 *   13 (52): sp
 *   14 (56): lr
 *   15 (60): stack_base
 */

    .section .text.save_register_context
    .global save_register_context
    .type save_register_context, %function
save_register_context:
    /* r0 = tcb */
    str r4,  [r0, #16]
    str r5,  [r0, #20]
    str r6,  [r0, #24]
    str r7,  [r0, #28]
    str r8,  [r0, #32]
    str r9,  [r0, #36]
    str r10, [r0, #40]
    str r11, [r0, #44]
    str r12, [r0, #48]
    mov r1, sp
    str r1,  [r0, #52]
    mov r1, lr
    str r1,  [r0, #56]
    bx lr

    .section .text.restore_register_context
    .global restore_register_context
    .type restore_register_context, %function
restore_register_context:
    /* r0 = tcb */
    ldr r1,  [r0, #52]
    mov sp, r1
    ldr r4,  [r0, #16]
    ldr r5,  [r0, #20]
    ldr r6,  [r0, #24]
    ldr r7,  [r0, #28]
    ldr r8,  [r0, #32]
    ldr r9,  [r0, #36]
    ldr r10, [r0, #40]
    ldr r11, [r0, #44]
    ldr r12, [r0, #48]
    ldr r1,  [r0, #56]
    mov lr, r1
    ldr r1,  [r0, #4]
    ldr r2,  [r0, #8]
    ldr r3,  [r0, #12]
    ldr r0,  [r0, #0]
    bx lr

    .section .text.save_context
    .global save_context
    .type save_context, %function
save_context:
    /* r0 = tcb, r1 = stack_top */
    push {r4, lr}
    str r4,  [r0, #16]
    str r5,  [r0, #20]
    str r6,  [r0, #24]
    str r7,  [r0, #28]
    str r8,  [r0, #32]
    str r9,  [r0, #36]
    str r10, [r0, #40]
    str r11, [r0, #44]
    str r12, [r0, #48]

    ldr r2, [r0, #60]      /* r2 = stack_base */
    mov r3, sp
    adds r3, r3, #8        /* adjust for push {r4, lr} */
    str r3, [r0, #52]      /* save sp */
    ldr r4, [sp, #4]       /* saved lr */
    str r4, [r0, #56]

    /* Copy stack from sp (r3) up to stack_base (r2) down to stack_top (r1) */
    b 2f
1:
    subs r2, r2, #4
    subs r1, r1, #4
    ldr r4, [r2]
    str r4, [r1]
2:
    cmp r2, r3
    bhi 1b

    pop {r4, pc}

    .section .text.swap_context
    .global swap_context
    .type swap_context, %function
swap_context:
    /* r0 = from_tcb, r1 = from_stack, r2 = to_tcb, r3 = to_stack */
    push {r0, r1, r2, r3, lr}

    cmp r0, #0
    beq 1f
    bl save_context
    ldr r2, [sp, #8]       /* reload to_tcb */
    ldr r3, [sp, #12]      /* reload to_stack */
1:
    /* Restore stack if to_stack != 0 */
    cmp r3, #0
    beq 3f

    ldr r0, [r2, #52]      /* r0 = to_tcb->sp */
    ldr r1, [r2, #60]      /* r1 = to_tcb->stack_base */
    mov sp, r0             /* switch sp */

    /* Copy from to_stack (r3) down into [r0..r1) */
    b 2f
4:
    subs r1, r1, #4
    subs r3, r3, #4
    ldr r4, [r3]
    str r4, [r1]
2:
    cmp r1, r0
    bhi 4b
    b 5f

3:
    add sp, sp, #20
5:
    mov r0, r2
    b restore_register_context

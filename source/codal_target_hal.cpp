#include "codal_target_hal.h"
#include "CodalFiber.h"
#include "CodalDmesg.h"
#include <stdlib.h>

extern "C" {

static volatile uint32_t irq_nesting = 0;
extern uint32_t __StackTop;
extern uint32_t __end__;

} // extern "C"

PROCESSOR_WORD_TYPE codal_heap_start = (PROCESSOR_WORD_TYPE)&__end__;

extern "C" {

struct RA4M1_TCB {
    uint32_t regs[13];
    uint32_t sp;
    uint32_t lr;
    uint32_t stack_base;
};

void SystemInit(void) {
    /* Vector table already set in Reset_Handler */
}

void ra4m1_clock_init(void) {
    /* Unlock clock & system control registers */
    R_PRCR = 0xA503U;

    /* Ensure HOCO (48 MHz) is running */
    R_HOCOCR = 0x00U;
    while ((R_OSCSF & 0x01U) == 0U) {
        __asm volatile ("nop");
    }

    /*
     * Set clock dividers:
     *   ICK  = 48 MHz (/1 = 0)
     *   FCK  = 24 MHz (/2 = 1)
     *   BCK  = 24 MHz (/2 = 1)
     *   PCKA = 48 MHz (/1 = 0)
     *   PCKB = 24 MHz (/2 = 1)
     *   PCKC = 48 MHz (/1 = 0)
     *   PCKD = 48 MHz (/1 = 0)
     */
    R_SCKDIVCR = (1UL << 28) | (0UL << 24) | (1UL << 16) | (0UL << 12) | (1UL << 8) | (0UL << 4) | 0UL;

    /* Select HOCO (0x00) as system clock source */
    R_SCKSCR = 0x00U;

    /* Lock PRCR */
    R_PRCR = 0xA500U;
}

void target_enable_irq() {
    if (irq_nesting > 0) {
        irq_nesting--;
    }
    if (irq_nesting == 0) {
        __enable_irq();
    }
}

void target_disable_irq() {
    __disable_irq();
    irq_nesting++;
}

void target_enable_irqn(int32_t irqn) {
    NVIC_EnableIRQ(irqn);
}

void target_disable_irqn(int32_t irqn) {
    NVIC_DisableIRQ(irqn);
}

void target_reset() {
    NVIC_SystemReset();
}

uint64_t target_get_serial() {
    /* RA4M1 128-bit Unique ID at 0x0100A150 */
    const volatile uint32_t *uid = (const volatile uint32_t *)0x0100A150UL;
    return ((uint64_t)uid[0] << 32) | (uid[1] ^ ((uint64_t)uid[2] << 16) ^ uid[3]);
}

void target_wait_for_event() {
    __WFI();
}

PROCESSOR_WORD_TYPE fiber_initial_stack_base() {
    return (PROCESSOR_WORD_TYPE)&__StackTop;
}

void *tcb_allocate() {
    return malloc(sizeof(RA4M1_TCB));
}

void tcb_configure_lr(void *tcb, PROCESSOR_WORD_TYPE function) {
    ((RA4M1_TCB *)tcb)->lr = function;
}

void tcb_configure_sp(void *tcb, PROCESSOR_WORD_TYPE sp) {
    ((RA4M1_TCB *)tcb)->sp = sp;
}

void tcb_configure_stack_base(void *tcb, PROCESSOR_WORD_TYPE stack_base) {
    ((RA4M1_TCB *)tcb)->stack_base = stack_base;
}

PROCESSOR_WORD_TYPE tcb_get_stack_base(void *tcb) {
    return ((RA4M1_TCB *)tcb)->stack_base;
}

PROCESSOR_WORD_TYPE get_current_sp() {
    uint32_t sp;
    __asm volatile ("mov %0, sp" : "=r" (sp));
    return sp;
}

PROCESSOR_WORD_TYPE tcb_get_sp(void *tcb) {
    return ((RA4M1_TCB *)tcb)->sp;
}

void tcb_configure_args(void *tcb, PROCESSOR_WORD_TYPE ep, PROCESSOR_WORD_TYPE cp, PROCESSOR_WORD_TYPE pm) {
    RA4M1_TCB *t = (RA4M1_TCB *)tcb;
    t->regs[0] = ep;
    t->regs[1] = cp;
    t->regs[2] = pm;
}

} // extern "C"

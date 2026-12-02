#ifndef PLATFORM_INCLUDES_H
#define PLATFORM_INCLUDES_H

#include <stdint.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdbool.h>
#include <string.h>

#include "ra4m1_regs.h"

#ifndef __ASM
#define __ASM __asm
#endif
#ifndef __INLINE
#define __INLINE inline
#endif

static __INLINE void __disable_irq(void) {
    __ASM volatile ("cpsid i" : : : "memory");
}

static __INLINE void __enable_irq(void) {
    __ASM volatile ("cpsie i" : : : "memory");
}

static __INLINE void __WFI(void) {
    __ASM volatile ("wfi");
}

static __INLINE void __WFE(void) {
    __ASM volatile ("wfe");
}

static __INLINE void __SEV(void) {
    __ASM volatile ("sev");
}

static __INLINE void __DSB(void) {
    __ASM volatile ("dsb 0xF" : : : "memory");
}

static __INLINE void __ISB(void) {
    __ASM volatile ("isb 0xF" : : : "memory");
}

static __INLINE uint32_t __get_PRIMASK(void) {
    uint32_t result;
    __ASM volatile ("MRS %0, primask" : "=r" (result));
    return result;
}

static __INLINE void __set_PRIMASK(uint32_t priMask) {
    __ASM volatile ("MSR primask, %0" : : "r" (priMask) : "memory");
}

#include "CodalConfig.h"

#endif

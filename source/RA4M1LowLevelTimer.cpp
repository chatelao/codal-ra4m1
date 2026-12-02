#include "RA4M1LowLevelTimer.h"
#include "CodalDmesg.h"

namespace codal {

static RA4M1LowLevelTimer *timerInstance = nullptr;

/* RA4M1 ICU Event ID for GPT0_CAPTURE_COMPARE_A */
#define RA4M1_ELC_EVENT_GPT0_CCMPA  0x057UL

RA4M1LowLevelTimer::RA4M1LowLevelTimer()
    : LowLevelTimer(2), irqn(0), clockSpeedKHz(1000), irqEnabled(false)
{
    timerInstance = this;
    bitMode = BitMode32;

    /* Enable GPT0 module (MSTPCRD bit 5 = 0 for GPT320..3) */
    R_PRCR = 0xA502U;
    R_MSTPCRD &= ~(1UL << 5);
    R_PRCR = 0xA500U;

    /* Unprotect GPT0 registers */
    R_GPT0->GTWP = 0xA5000000UL;
    R_GPT0->GTSTP = 1UL;
    R_GPT0->GTCNT = 0UL;
    R_GPT0->GTPR = 0xFFFFFFFFUL;
    /* PCLKD (48 MHz) / 16 = 3 MHz (TPCS = 2 in bits 26:24) */
    R_GPT0->GTCR = (2UL << 24);
    R_GPT0->GTUDDTYC = 1UL; /* Count up */

    /* Link GPT0_CCMPA to ICU IRQ0 */
    R_IELSR(irqn) = RA4M1_ELC_EVENT_GPT0_CCMPA;
    NVIC_SetPriority(irqn, 2);
}

int RA4M1LowLevelTimer::enable() {
    R_GPT0->GTSTR = 1UL;
    return DEVICE_OK;
}

int RA4M1LowLevelTimer::enableIRQ() {
    irqEnabled = true;
    R_GPT0->GTINTAD |= (1UL << 0); /* GTINTA */
    NVIC_ClearPendingIRQ(irqn);
    NVIC_EnableIRQ(irqn);
    return DEVICE_OK;
}

int RA4M1LowLevelTimer::disable() {
    R_GPT0->GTSTP = 1UL;
    return DEVICE_OK;
}

int RA4M1LowLevelTimer::disableIRQ() {
    irqEnabled = false;
    R_GPT0->GTINTAD &= ~(1UL << 0);
    NVIC_DisableIRQ(irqn);
    return DEVICE_OK;
}

int RA4M1LowLevelTimer::reset() {
    R_GPT0->GTCLR = 1UL;
    return DEVICE_OK;
}

int RA4M1LowLevelTimer::setMode(TimerMode t) {
    (void)t;
    return DEVICE_OK;
}

int RA4M1LowLevelTimer::setCompare(uint8_t channel, uint32_t value) {
    uint32_t ticks = value * 3UL;
    if (channel == 0) {
        R_GPT0->GTCCRA = ticks;
        R_GPT0->GTINTAD |= (1UL << 0);
    } else if (channel == 1) {
        R_GPT0->GTCCRB = ticks;
        R_GPT0->GTINTAD |= (1UL << 1);
    }
    return DEVICE_OK;
}

int RA4M1LowLevelTimer::offsetCompare(uint8_t channel, uint32_t value) {
    uint32_t ticks = value * 3UL;
    if (channel == 0) {
        R_GPT0->GTCCRA += ticks;
    } else if (channel == 1) {
        R_GPT0->GTCCRB += ticks;
    }
    return DEVICE_OK;
}

int RA4M1LowLevelTimer::clearCompare(uint8_t channel) {
    if (channel == 0) {
        R_GPT0->GTINTAD &= ~(1UL << 0);
        R_GPT0->GTCCRA = 0;
    } else if (channel == 1) {
        R_GPT0->GTINTAD &= ~(1UL << 1);
        R_GPT0->GTCCRB = 0;
    }
    return DEVICE_OK;
}

uint32_t RA4M1LowLevelTimer::captureCounter() {
    return R_GPT0->GTCNT / 3UL;
}

int RA4M1LowLevelTimer::setClockSpeed(uint32_t speedKHz) {
    clockSpeedKHz = speedKHz;
    return DEVICE_OK;
}

int RA4M1LowLevelTimer::setBitMode(TimerBitMode t) {
    bitMode = t;
    return DEVICE_OK;
}

void RA4M1LowLevelTimer::handleIRQ() {
    uint32_t st = R_GPT0->GTST;
    uint16_t mask = 0;
    if (st & (1UL << 0)) mask |= (1U << 0);
    if (st & (1UL << 1)) mask |= (1U << 1);
    R_GPT0->GTST = 0UL;
    R_IELSR(irqn) &= ~(1UL << 16);
    if (timer_pointer && mask) {
        timer_pointer(mask);
    }
}

extern "C" void ICU_IRQ0_Handler(void) {
    if (timerInstance) {
        timerInstance->handleIRQ();
    }
}

} // namespace codal

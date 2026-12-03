#include "RA4M1Analog.h"

namespace codal {

#define RA4M1_ELC_EVENT_COMP_LP_0  0x027UL
#define RA4M1_ELC_EVENT_COMP_LP_1  0x028UL

static void setAnalogPin(uint8_t port, uint8_t pin) {
    volatile uint32_t *pfs = ra4m1_pfs_reg(port, pin);
    R_PMISC_PWPR = 0x00U;
    R_PMISC_PWPR = 0x40U;
    *pfs = (*pfs & ~(PFS_PDR | PFS_PMR | PFS_PCR)) | PFS_ASEL;
    R_PMISC_PWPR = 0x00U;
    R_PMISC_PWPR = 0x80U;
}

/* ---- RA4M1OpAmp ---- */

int RA4M1OpAmp::start(int channel, int mode) {
    if (channel != 0) return DEVICE_NOT_SUPPORTED;

    /* Enable OPAMP module (MSTPCRD bit 31 = 0) */
    R_PRCR = 0xA502U;
    R_MSTPCRD &= ~(1UL << 31);
    R_PRCR = 0xA500U;

    /* Configure AMP0+ (P000 / D1), AMP0- (P001 / D2), AMP0O (P002 / D3) as analog */
    setAnalogPin(0, 0);
    setAnalogPin(0, 1);
    setAnalogPin(0, 2);

    /* mode: 0 = HighSpeed (AMPSP=1), 1 = LowPower (AMPSP=0) */
    R_OPAMP->AMPMC = (mode == 0) ? (1U << 7) : 0x00U;
    R_OPAMP->AMPTRS = 0x00U;
    R_OPAMP->AMPC |= (1U << 0);
    return DEVICE_OK;
}

int RA4M1OpAmp::stop(int channel) {
    if (channel != 0) return DEVICE_NOT_SUPPORTED;
    R_OPAMP->AMPC &= ~(1U << 0);
    return DEVICE_OK;
}

bool RA4M1OpAmp::isRunning(int channel) {
    if (channel != 0) return false;
    return (R_OPAMP->AMPMON & (1U << 0)) != 0;
}

/* ---- RA4M1Comparator ---- */

static RA4M1Comparator *compInstance = nullptr;

RA4M1Comparator::RA4M1Comparator() {
    irqCb[0] = nullptr;
    irqCb[1] = nullptr;
    irqn[0] = 1;
    irqn[1] = 2;
    compInstance = this;
}

int RA4M1Comparator::start(int channel, int refSource, int filter, bool inverted) {
    if (channel < 0 || channel > 1) return DEVICE_NOT_SUPPORTED;

    /* Enable ACMPLP module (MSTPCRD bit 29 = 0) */
    R_PRCR = 0xA502U;
    R_MSTPCRD &= ~(1UL << 29);
    R_PRCR = 0xA500U;

    /* Configure input pins as analog: CMP0 -> P100 (D5) / P101; CMP1 -> P102 / P103 */
    if (channel == 0) {
        setAnalogPin(1, 0);
        if (refSource == 0) setAnalogPin(1, 1);
    } else {
        setAnalogPin(1, 2);
        if (refSource == 0) setAnalogPin(1, 3);
    }

    /* Disable channel before configuring */
    uint8_t enBit = (channel == 0) ? (1U << 0) : (1U << 4);
    R_ACMPLP->COMPMDR &= ~enBit;

    /* Select input & reference in COMPSEL0 / COMPSEL1 */
    uint8_t shift = (channel == 0) ? 0 : 4;
    R_ACMPLP->COMPSEL0 = (R_ACMPLP->COMPSEL0 & ~(0x07U << shift)) | (0x01U << shift); /* CMPINn */
    uint8_t refSel = 0x01U; /* External CMPREFn */
    if (refSource == 1) refSel = 0x04U; /* Internal IVREF */
    else if (refSource == 2) refSel = 0x02U; /* Internal DAC12 (DA0) */
    R_ACMPLP->COMPSEL1 = (R_ACMPLP->COMPSEL1 & ~(0x07U << shift)) | (refSel << shift);

    /* Filter setting (2 bits per channel: C0FCK[1:0], C1FCK[5:4]) */
    uint8_t fck = (uint8_t)(filter & 0x03U);
    R_ACMPLP->COMPFIR = (R_ACMPLP->COMPFIR & ~(0x03U << shift)) | (fck << shift);

    /* Output polarity (C0OP = bit 1, C1OP = bit 5) */
    uint8_t opBit = (channel == 0) ? (1U << 1) : (1U << 5);
    if (inverted) R_ACMPLP->COMPOCR |= opBit;
    else R_ACMPLP->COMPOCR &= ~opBit;

    /* Enable comparator */
    R_ACMPLP->COMPMDR |= enBit;
    return DEVICE_OK;
}

int RA4M1Comparator::setThresholdMv(int channel, int millivolts) {
    (void)channel;
    if (millivolts < 0) millivolts = 0;
    if (millivolts > 3300) millivolts = 3300;

    /* Enable DAC12 module (MSTPCRD bit 20 = 0) */
    R_PRCR = 0xA502U;
    R_MSTPCRD &= ~(1UL << 20);
    R_PRCR = 0xA500U;

    uint16_t raw = (uint16_t)(((uint32_t)millivolts * 4095UL) / 3300UL);
    R_DAC->DADPR = 0x00U; /* Right-justified */
    R_DAC->DADR0 = raw;
    R_DAC->DACR |= (1U << 6); /* DAOE0 = 1 */
    return DEVICE_OK;
}

int RA4M1Comparator::stop(int channel) {
    if (channel < 0 || channel > 1) return DEVICE_NOT_SUPPORTED;
    uint8_t enBit = (channel == 0) ? (1U << 0) : (1U << 4);
    uint8_t ieBit = (channel == 0) ? (1U << 0) : (1U << 4);
    R_ACMPLP->COMPOCR &= ~ieBit;
    R_ACMPLP->COMPMDR &= ~enBit;
    NVIC_DisableIRQ(irqn[channel]);
    irqCb[channel] = nullptr;
    return DEVICE_OK;
}

bool RA4M1Comparator::getOutput(int channel) {
    if (channel < 0 || channel > 1) return false;
    uint8_t monBit = (channel == 0) ? (1U << 3) : (1U << 7);
    return (R_ACMPLP->COMPMDR & monBit) != 0;
}

int RA4M1Comparator::enableInterrupt(int channel, int edge, void (*cb)(int channel, bool state)) {
    if (channel < 0 || channel > 1) return DEVICE_NOT_SUPPORTED;
    irqCb[channel] = cb;

    uint8_t shift = (channel == 0) ? 0 : 4;
    /* Edge select in COMPFIR bits 2:3 (C0EDG/C0EPO) or 6:7 (C1EDG/C1EPO) */
    uint8_t edgeBits = 0;
    if (edge == 1) edgeBits = 0x01U;      /* Rising */
    else if (edge == 2) edgeBits = 0x02U; /* Falling */
    else edgeBits = 0x03U;                /* Both */
    R_ACMPLP->COMPFIR = (R_ACMPLP->COMPFIR & ~(0x0CU << shift)) | ((edgeBits << 2) << shift);

    uint8_t ieBit = (channel == 0) ? (1U << 0) : (1U << 4);
    R_ACMPLP->COMPOCR |= ieBit;

    R_IELSR(irqn[channel]) = (channel == 0) ? RA4M1_ELC_EVENT_COMP_LP_0 : RA4M1_ELC_EVENT_COMP_LP_1;
    NVIC_SetPriority(irqn[channel], 3);
    NVIC_ClearPendingIRQ(irqn[channel]);
    NVIC_EnableIRQ(irqn[channel]);
    return DEVICE_OK;
}

int RA4M1Comparator::setWindowMode(bool enabled) {
    if (enabled) {
        R_ACMPLP->COMPMDR |= (1U << 1) | (1U << 5); /* C0WDE | C1WDE */
    } else {
        R_ACMPLP->COMPMDR &= ~((1U << 1) | (1U << 5));
    }
    return DEVICE_OK;
}

void RA4M1Comparator::handleIRQ(int channel) {
    R_IELSR(irqn[channel]) &= ~(1UL << 16);
    if (irqCb[channel]) {
        irqCb[channel](channel, getOutput(channel));
    }
}

RA4M1OpAmp ra4m1OpAmp;
RA4M1Comparator ra4m1Comparator;

extern "C" void ICU_IRQ1_Handler(void) {
    if (compInstance) compInstance->handleIRQ(0);
}

extern "C" void ICU_IRQ2_Handler(void) {
    if (compInstance) compInstance->handleIRQ(1);
}

} // namespace codal

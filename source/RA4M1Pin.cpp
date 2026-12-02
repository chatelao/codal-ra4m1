#include "RA4M1Pin.h"
#include "CodalFiber.h"

namespace codal {

RA4M1Pin::RA4M1Pin(int id, PinNumber name, PinCapability capability)
    : Pin(id, name, capability),
      port((uint8_t)((name >> 4) & 0x0F)),
      pinNum((uint8_t)(name & 0x0F)),
      pullMode(PullMode::None),
      pwmPeriodUs(20000),
      pwmDuty(0)
{
}

void RA4M1Pin::unlockPFS() {
    R_PMISC_PWPR = 0x00U;
    R_PMISC_PWPR = 0x40U;
}

void RA4M1Pin::lockPFS() {
    R_PMISC_PWPR = 0x00U;
    R_PMISC_PWPR = 0x80U;
}

int RA4M1Pin::setDigitalValue(int value) {
    volatile uint32_t *pfs = ra4m1_pfs_reg(port, pinNum);
    unlockPFS();
    uint32_t v = *pfs;
    v &= ~(PFS_PMR | PFS_ASEL);
    v |= PFS_PDR;
    if (value) {
        v |= PFS_PODR;
    } else {
        v &= ~PFS_PODR;
    }
    *pfs = v;
    lockPFS();
    return DEVICE_OK;
}

int RA4M1Pin::getDigitalValue() {
    volatile uint32_t *pfs = ra4m1_pfs_reg(port, pinNum);
    unlockPFS();
    uint32_t v = *pfs;
    v &= ~(PFS_PMR | PFS_ASEL | PFS_PDR);
    if (pullMode == PullMode::Up) {
        v |= PFS_PCR;
    } else {
        v &= ~PFS_PCR;
    }
    *pfs = v;
    lockPFS();
    return ((*pfs) & PFS_PIDR) ? 1 : 0;
}

int RA4M1Pin::getDigitalValue(PullMode pull) {
    setPull(pull);
    return getDigitalValue();
}

int RA4M1Pin::setPull(PullMode pull) {
    pullMode = pull;
    volatile uint32_t *pfs = ra4m1_pfs_reg(port, pinNum);
    unlockPFS();
    if (pull == PullMode::Up) {
        *pfs |= PFS_PCR;
    } else {
        *pfs &= ~PFS_PCR;
    }
    lockPFS();
    return DEVICE_OK;
}

int RA4M1Pin::adcChannelForPin() const {
    uint8_t enc = (uint8_t)((port << 4) | pinNum);
    switch (enc) {
        case 0x00: return 0;  /* P000 -> AN000 (D1) */
        case 0x01: return 1;  /* P001 -> AN001 (D2) */
        case 0x02: return 2;  /* P002 -> AN002 (D3) */
        case 0x0E: return 9;  /* P014 -> AN009 (D0) */
        case 0x0F: return 10; /* P015 -> AN010 (ADC_BAT) */
        case 0x10: return 22; /* P100 -> AN022 (D5) */
        case 0x11: return 21; /* P101 -> AN021 (D15) */
        case 0x12: return 20; /* P102 -> AN020 (D17) */
        case 0x13: return 19; /* P103 -> AN019 (D18) */
        default:   return -1;
    }
}

int RA4M1Pin::getAnalogValue() {
    int ch = adcChannelForPin();
    if (ch < 0) return 0;

    /* Enable ADC140 module (MSTPCRD bit 16 = 0) */
    R_PRCR = 0xA502U;
    R_MSTPCRD &= ~(1UL << 16);
    R_PRCR = 0xA500U;

    /* Configure pin as analog input */
    volatile uint32_t *pfs = ra4m1_pfs_reg(port, pinNum);
    unlockPFS();
    *pfs = (*pfs & ~(PFS_PDR | PFS_PMR | PFS_PCR)) | PFS_ASEL;
    lockPFS();

    /* Single scan on selected channel, 14-bit right-aligned */
    R_ADC0->ADCSR = 0x0000U;
    if (ch < 16) {
        R_ADC0->ADANSA0 = (uint16_t)(1U << ch);
        R_ADC0->ADANSA1 = 0U;
    } else {
        R_ADC0->ADANSA0 = 0U;
        R_ADC0->ADANSA1 = (uint16_t)(1U << (ch - 16));
    }

    /* Start conversion (ADST = bit 15) */
    R_ADC0->ADCSR |= (1U << 15);
    while (R_ADC0->ADCSR & (1U << 15)) {
        __asm volatile ("nop");
    }

    /* Scale 14-bit (0..16383) to MakeCode 10-bit (0..1023) */
    uint16_t raw = R_ADC0->ADDR[ch] & 0x3FFFU;
    return (int)(raw >> 4);
}

int RA4M1Pin::setAnalogValue(int value) {
    if (value < 0) value = 0;
    if (value > 1023) value = 1023;
    pwmDuty = (uint16_t)value;
    setDigitalValue(value >= 512 ? 1 : 0);
    return DEVICE_OK;
}

int RA4M1Pin::setServoValue(int value, int range, int center) {
    (void)value; (void)range; (void)center;
    return DEVICE_OK;
}

int RA4M1Pin::setServoPulseUs(uint32_t pulseWidth) {
    (void)pulseWidth;
    return DEVICE_OK;
}

int RA4M1Pin::setAnalogPeriod(int period) {
    pwmPeriodUs = (uint32_t)period * 1000UL;
    return DEVICE_OK;
}

int RA4M1Pin::setAnalogPeriodUs(uint32_t period) {
    pwmPeriodUs = period;
    return DEVICE_OK;
}

uint32_t RA4M1Pin::getAnalogPeriodUs() {
    return pwmPeriodUs;
}

int RA4M1Pin::isTouched() {
    return 0;
}

int RA4M1Pin::eventOn(int eventType) {
    (void)eventType;
    return DEVICE_OK;
}

} // namespace codal

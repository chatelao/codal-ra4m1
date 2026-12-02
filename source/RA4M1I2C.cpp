#include "RA4M1I2C.h"
#include "Timer.h"

namespace codal {

RA4M1I2C::RA4M1I2C(Pin &sda, Pin &scl)
    : I2C(sda, scl),
      sdaPin(static_cast<RA4M1Pin &>(sda)),
      sclPin(static_cast<RA4M1Pin &>(scl)),
      freqHz(100000),
      halfPeriodUs(5),
      initialized(false)
{
}

void RA4M1I2C::delayHalf() {
    if (halfPeriodUs > 0) {
        system_timer_wait_us(halfPeriodUs);
    }
}

void RA4M1I2C::sdaHigh() {
    sdaPin.getDigitalValue(PullMode::Up);
}

void RA4M1I2C::sdaLow() {
    sdaPin.setDigitalValue(0);
}

void RA4M1I2C::sclHigh() {
    sclPin.getDigitalValue(PullMode::Up);
}

void RA4M1I2C::sclLow() {
    sclPin.setDigitalValue(0);
}

bool RA4M1I2C::readSda() {
    return sdaPin.getDigitalValue(PullMode::Up) != 0;
}

void RA4M1I2C::initBus() {
    if (!initialized) {
        sdaHigh();
        sclHigh();
        initialized = true;
    }
}

int RA4M1I2C::setFrequency(uint32_t frequency) {
    freqHz = frequency ? frequency : 100000;
    uint32_t hp = 500000UL / freqHz;
    halfPeriodUs = hp ? hp : 1;
    return DEVICE_OK;
}

int RA4M1I2C::redirect(Pin &sda, Pin &scl) {
    sdaPin = static_cast<RA4M1Pin &>(sda);
    sclPin = static_cast<RA4M1Pin &>(scl);
    initialized = false;
    return DEVICE_OK;
}

int RA4M1I2C::start() {
    initBus();
    sdaHigh();
    sclHigh();
    delayHalf();
    sdaLow();
    delayHalf();
    sclLow();
    return DEVICE_OK;
}

int RA4M1I2C::stop() {
    sdaLow();
    delayHalf();
    sclHigh();
    delayHalf();
    sdaHigh();
    delayHalf();
    return DEVICE_OK;
}

int RA4M1I2C::write(uint8_t data) {
    initBus();
    for (int i = 7; i >= 0; i--) {
        if (data & (1U << i)) sdaHigh();
        else sdaLow();
        delayHalf();
        sclHigh();
        delayHalf();
        sclLow();
    }
    sdaHigh();
    delayHalf();
    sclHigh();
    delayHalf();
    bool nack = readSda();
    sclLow();
    return nack ? DEVICE_I2C_ERROR : DEVICE_OK;
}

int RA4M1I2C::read(AcknowledgeType ack) {
    initBus();
    uint8_t val = 0;
    sdaHigh();
    for (int i = 7; i >= 0; i--) {
        delayHalf();
        sclHigh();
        delayHalf();
        if (readSda()) val |= (1U << i);
        sclLow();
    }
    if (ack == ACK) sdaLow();
    else sdaHigh();
    delayHalf();
    sclHigh();
    delayHalf();
    sclLow();
    sdaHigh();
    return (int)val;
}

} // namespace codal

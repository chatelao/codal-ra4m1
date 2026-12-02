#ifndef RA4M1_PIN_H
#define RA4M1_PIN_H

#include "Pin.h"
#include "ra4m1_regs.h"

namespace codal {

class RA4M1Pin : public Pin {
    uint8_t port;
    uint8_t pinNum;
    PullMode pullMode;
    uint32_t pwmPeriodUs;
    uint16_t pwmDuty;

    void unlockPFS();
    void lockPFS();
    int adcChannelForPin() const;

public:
    RA4M1Pin(int id, PinNumber name, PinCapability capability);

    virtual int setDigitalValue(int value) override;
    virtual int getDigitalValue() override;
    virtual int getDigitalValue(PullMode pull) override;
    virtual int setAnalogValue(int value) override;
    virtual int setServoValue(int value, int range = DEVICE_PIN_DEFAULT_SERVO_RANGE, int center = DEVICE_PIN_DEFAULT_SERVO_CENTER) override;
    virtual int getAnalogValue() override;
    virtual int isTouched() override;
    virtual int setServoPulseUs(uint32_t pulseWidth) override;
    virtual int setAnalogPeriod(int period) override;
    virtual int setAnalogPeriodUs(uint32_t period) override;
    virtual uint32_t getAnalogPeriodUs() override;
    virtual int setPull(PullMode pull) override;
    virtual int eventOn(int eventType) override;

    uint8_t getPort() const { return port; }
    uint8_t getPinNum() const { return pinNum; }
};

} // namespace codal

#endif

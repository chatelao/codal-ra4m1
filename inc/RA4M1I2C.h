#ifndef RA4M1_I2C_H
#define RA4M1_I2C_H

#include "I2C.h"
#include "RA4M1Pin.h"

namespace codal {

class RA4M1I2C : public I2C {
    RA4M1Pin &sdaPin;
    RA4M1Pin &sclPin;
    uint32_t freqHz;
    uint32_t halfPeriodUs;
    bool initialized;

    void initBus();
    void sdaHigh();
    void sdaLow();
    void sclHigh();
    void sclLow();
    bool readSda();
    void delayHalf();

protected:
    virtual int start() override;
    virtual int stop() override;
    virtual int write(uint8_t data) override;
    virtual int read(AcknowledgeType ack = ACK) override;

public:
    using I2C::read;
    using I2C::write;
    RA4M1I2C(Pin &sda, Pin &scl);
    virtual int setFrequency(uint32_t frequency) override;
    virtual int redirect(Pin &sda, Pin &scl) override;
};

} // namespace codal

#endif

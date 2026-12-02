#ifndef RA4M1_LOW_LEVEL_TIMER_H
#define RA4M1_LOW_LEVEL_TIMER_H

#include "LowLevelTimer.h"
#include "ra4m1_regs.h"

namespace codal {

class RA4M1LowLevelTimer : public LowLevelTimer {
    uint8_t irqn;
    uint32_t clockSpeedKHz;
    bool irqEnabled;

public:
    RA4M1LowLevelTimer();
    virtual int enable() override;
    virtual int enableIRQ() override;
    virtual int disable() override;
    virtual int disableIRQ() override;
    virtual int reset() override;
    virtual int setMode(TimerMode t) override;
    virtual int setCompare(uint8_t channel, uint32_t value) override;
    virtual int offsetCompare(uint8_t channel, uint32_t value) override;
    virtual int clearCompare(uint8_t channel) override;
    virtual uint32_t captureCounter() override;
    virtual int setClockSpeed(uint32_t speedKHz) override;
    virtual int setBitMode(TimerBitMode t) override;

    void handleIRQ();
};

} // namespace codal

#endif

#ifndef RA4M1_ANALOG_H
#define RA4M1_ANALOG_H

#include "CodalConfig.h"
#include "ErrorNo.h"
#include "ra4m1_regs.h"

namespace codal {

class AnalogOpAmp {
public:
    virtual int start(int channel, int mode) = 0;
    virtual int setTopology(int channel, int topology) { (void)channel; (void)topology; return DEVICE_NOT_SUPPORTED; }
    virtual int stop(int channel) = 0;
    virtual bool isRunning(int channel) = 0;
};

class AnalogComparator {
public:
    virtual int start(int channel, int refSource, int filter, bool inverted) = 0;
    virtual int setThresholdMv(int channel, int millivolts) { (void)channel; (void)millivolts; return DEVICE_NOT_SUPPORTED; }
    virtual int stop(int channel) = 0;
    virtual bool getOutput(int channel) = 0;
    virtual int enableInterrupt(int channel, int edge, void (*cb)(int channel, bool state)) = 0;
    virtual int setWindowMode(bool enabled) { (void)enabled; return DEVICE_NOT_SUPPORTED; }
};

class RA4M1OpAmp : public AnalogOpAmp {
public:
    virtual int start(int channel, int mode) override;
    virtual int stop(int channel) override;
    virtual bool isRunning(int channel) override;
};

class RA4M1Comparator : public AnalogComparator {
    void (*irqCb[2])(int channel, bool state);
    uint8_t irqn[2];

public:
    RA4M1Comparator();
    virtual int start(int channel, int refSource, int filter, bool inverted) override;
    virtual int setThresholdMv(int channel, int millivolts) override;
    virtual int stop(int channel) override;
    virtual bool getOutput(int channel) override;
    virtual int enableInterrupt(int channel, int edge, void (*cb)(int channel, bool state)) override;
    virtual int setWindowMode(bool enabled) override;

    void handleIRQ(int channel);
};

extern RA4M1OpAmp ra4m1OpAmp;
extern RA4M1Comparator ra4m1Comparator;

} // namespace codal

#endif

#ifndef RA4M1_SPI_H
#define RA4M1_SPI_H

#include "SPI.h"
#include "RA4M1Pin.h"

namespace codal {

class RA4M1SPI : public SPI {
    RA4M1Pin &mosiPin;
    RA4M1Pin &misoPin;
    RA4M1Pin &sckPin;
    uint32_t freqHz;
    int spiMode;
    int bitCount;
    bool initialized;

    void initPins();

public:
    RA4M1SPI(Pin &mosi, Pin &miso, Pin &sck);
    virtual int setFrequency(uint32_t frequency) override;
    virtual int setMode(int mode, int bits = 8) override;
    virtual int write(int data) override;
    virtual int redirect(Pin &mosi, Pin &miso, Pin &sck) override;
};

} // namespace codal

#endif

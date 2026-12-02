#include "RA4M1SPI.h"
#include "Timer.h"

namespace codal {

RA4M1SPI::RA4M1SPI(Pin &mosi, Pin &miso, Pin &sck)
    : mosiPin(static_cast<RA4M1Pin &>(mosi)),
      misoPin(static_cast<RA4M1Pin &>(miso)),
      sckPin(static_cast<RA4M1Pin &>(sck)),
      freqHz(1000000),
      spiMode(0),
      bitCount(8),
      initialized(false)
{
}

void RA4M1SPI::initPins() {
    if (!initialized) {
        int cpol = (spiMode >> 1) & 1;
        sckPin.setDigitalValue(cpol);
        mosiPin.setDigitalValue(0);
        misoPin.getDigitalValue(PullMode::None);
        initialized = true;
    }
}

int RA4M1SPI::setFrequency(uint32_t frequency) {
    freqHz = frequency ? frequency : 1000000;
    return DEVICE_OK;
}

int RA4M1SPI::setMode(int mode, int bits) {
    spiMode = mode & 3;
    bitCount = (bits >= 4 && bits <= 16) ? bits : 8;
    initialized = false;
    return DEVICE_OK;
}

int RA4M1SPI::redirect(Pin &mosi, Pin &miso, Pin &sck) {
    mosiPin = static_cast<RA4M1Pin &>(mosi);
    misoPin = static_cast<RA4M1Pin &>(miso);
    sckPin = static_cast<RA4M1Pin &>(sck);
    initialized = false;
    return DEVICE_OK;
}

int RA4M1SPI::write(int data) {
    initPins();
    int cpol = (spiMode >> 1) & 1;
    int cpha = spiMode & 1;
    int rx = 0;

    for (int i = bitCount - 1; i >= 0; i--) {
        int outBit = (data >> i) & 1;
        if (cpha == 0) {
            mosiPin.setDigitalValue(outBit);
            sckPin.setDigitalValue(cpol ^ 1);
            rx = (rx << 1) | (misoPin.getDigitalValue() ? 1 : 0);
            sckPin.setDigitalValue(cpol);
        } else {
            sckPin.setDigitalValue(cpol ^ 1);
            mosiPin.setDigitalValue(outBit);
            sckPin.setDigitalValue(cpol);
            rx = (rx << 1) | (misoPin.getDigitalValue() ? 1 : 0);
        }
    }
    return rx;
}

} // namespace codal

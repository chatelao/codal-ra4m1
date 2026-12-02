#include "RA4M1.h"

int main() {
    codal::RA4M1Pin led(0, 0x0B, codal::PIN_CAPABILITY_DIGITAL); // P011
    while (1) {
        led.setDigitalValue(0);
        for (volatile int i = 0; i < 500000; i++) {}
        led.setDigitalValue(1);
        for (volatile int i = 0; i < 500000; i++) {}
    }
}

#include <Arduino.h>
#include <stdint.h>

#include "WS2811.h"

// PORTB = *(volatile uint8_t*)(5 + 32);
typedef WS2811<37, 5> leds;

void setup() {  
    Serial.begin(115200);
    while (!Serial);
    leds::power_up_delay();
    leds::begin();
    leds::reset();
}

void loop() {
    for (uint8_t i = 0; i < 100; i++) {
        WS2811Color color(i*2,200-i*2,i);
        leds::write(color);
    }
    delay(10);
}

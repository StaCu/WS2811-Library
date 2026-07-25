#include <Arduino.h>

#include "WS2811.h"
#include "NBitArray.h"

// PORTB = *(volatile uint8_t*)(5 + 32);
typedef WS2811<37, 5> leds;

WS2811Color palette[16] = {
    WS2811Color(0, 0, 0),
    WS2811Color(127, 0, 0),
    WS2811Color(0, 127, 0),
    WS2811Color(0, 0, 127),
    WS2811Color(127, 127, 0),
    WS2811Color(127, 0, 127),
    WS2811Color(0, 127, 127),
    WS2811Color(127, 64, 0),
    WS2811Color(127, 0, 64),
    WS2811Color(127, 64, 64),
    WS2811Color(64, 127, 0),
    WS2811Color(0, 127, 64),
    WS2811Color(64, 127, 64),
    WS2811Color(64, 0, 127),
    WS2811Color(0, 64, 127),
    WS2811Color(64, 64, 127)
};

NBitArray<100, 4> indices;

void setup() {
    Serial.begin(9600);
    while (!Serial) {}
    Serial.println("start");
    
    leds::power_up_delay();
    leds::begin();

    for (int8_t i = 0; i < 100; i++) {
        indices.set(i,rand()%14+1);
    }

    leds::reset();
}

void loop() {
    delay(500);

    // slow
	for (uint16_t i = 0; i < 100; i++) {
		leds::write(palette[indices.get(i)]);
	}

    // fast
    leds::write_nbit_color_table(100, palette, indices.getDataPtr(), 4);
}

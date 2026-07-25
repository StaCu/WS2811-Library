# WS2811 Library

A library for controlling WS2811 LEDs.
Memory on microcontrollers is limited, yet storing the color of hundreds of LEDs in contiguous memory is often necessary to meet the strict timing when writing the color data to the LEDs.
This library implements color palettes with up to 256 colors for WS2811 LEDs.

The controller code is hand optimized AVR assembly, which runs through the color index list as fast as possible.

Look at the examples to get an idea for how to use.

Can also be included as a header only library.

## Build

```sh
cd examples/**
platformio run
```

## How it works

Retrieving the next color to display takes valuable processor time, which could be used elsewhere.
By using this libraries specialized functionality, loading the next index, then loading the corresponding color from the palette is interleaved with the pin toggles for transmitting data to the WS2811 leds, thus saving itme.

```c++
// slow
for (uint16_t i = 0; i < 100; i++) {
    leds::write(palette[indices.get(i)]);
}

// fast
leds::write_nbit_color_table(100, palette, indices.getDataPtr(), 4);
```

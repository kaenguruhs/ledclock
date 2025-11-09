#pragma once
#include <FastLED.h>
#include <vector>

class LEDController {
private:
    CRGB* leds;
    uint16_t numLeds;

public:
    LEDController(CRGB* ledsArray, uint16_t count) : leds(ledsArray), numLeds(count) {}

    // Einzelne Farbe auf alle LEDs anwenden
    void applyColor(CRGB color, uint8_t brightness = 255) {
        CRGB c = color;
        c.nscale8(brightness);
        for (uint16_t i = 0; i < numLeds; i++) leds[i] = c;
        FastLED.show();
    }

    // Farben von einem Vector auf LEDs anwenden
    void applyColors(const std::vector<CRGB>& colors) {
        for (uint16_t i = 0; i < numLeds && i < colors.size(); i++) {
            leds[i] = colors[i];
        }
        FastLED.show();
    }

    void clear() {
        applyColor(CRGB::Black);
    }

    // Effekte
    void fadeBlue(uint8_t& value, int8_t& delta) {
        value += delta;
        if (value == 0 || value == 255) delta = -delta;
        applyColor(CRGB::Blue, value);
    }

    void pulseColor(CRGB color, float& brightness, float& step) {
        brightness += step;
        if (brightness >= 255.0 || brightness <= 0.0) step = -step;
        applyColor(color, (uint8_t)brightness);
    }
};

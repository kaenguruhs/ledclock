#include "DisplayManager.h"
#include <FastLED.h>
#include <math.h>

DisplayManager::DisplayManager(LEDController& ledCtrl, uint16_t numLeds) 
    : leds(ledCtrl), numLeds(numLeds) {
    pageColors.resize(numLeds, CRGB::Black);
    for (int i = 0; i <= (int)DisplayMode::FATAL; i++)
        states.push_back({ (DisplayMode)i, false });
}

void DisplayManager::setActive(DisplayMode mode, bool active) {
    for (auto& s : states)
        if (s.mode == mode) s.active = active;
}

void DisplayManager::setPageColors(const std::vector<CRGB>& colors) {
    pageColors = colors;
}

void DisplayManager::update() {
    DisplayMode topMode = getHighestActiveMode();

    switch (topMode) {
        case DisplayMode::PAGE:
            leds.applyColor(CRGB::Black); // Page wird über pageColors gesetzt
            leds.applyColors(pageColors);
            break;
        case DisplayMode::WIFI_CONNECT:
            renderBlink(CRGB::Blue, 500);
            break;
        case DisplayMode::OTA:
            renderPulse(CRGB::Red, 500);
            break;
        case DisplayMode::ERROR:
            leds.applyColor(CRGB::Orange);
            break;
        case DisplayMode::FATAL:
            renderPulse(CRGB::Red, 1000);
            break;
    }
}

DisplayMode DisplayManager::getHighestActiveMode() {
    for (int i = (int)DisplayMode::FATAL; i >= 0; --i)
        if (states[i].active) return (DisplayMode)i;
    return DisplayMode::PAGE;
}

void DisplayManager::renderBlink(CRGB color, unsigned long intervalMs) {
    unsigned long now = millis();
    if (now - lastToggle > intervalMs) {
        blinkState = !blinkState;
        lastToggle = now;
    }
    leds.applyColor(blinkState ? color : CRGB::Black);
}

void DisplayManager::renderPulse(CRGB color, int cycleMs) {
    float phase = (millis() % cycleMs) / (float)cycleMs;
    uint8_t brightness = (sin(phase * 2 * PI) * 0.5 + 0.5) * 255;
    CRGB c = color;
    c.nscale8_video(brightness);
    leds.applyColor(c);
}

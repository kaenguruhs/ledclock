#pragma once
#include "../utils/LEDController.h"
#include <vector>

enum class DisplayMode {
    PAGE = 0,
    WIFI_CONNECT = 1,
    OTA = 2,
    ERROR = 3,
    FATAL = 4
};

struct DisplayState {
    DisplayMode mode;
    bool active;
};

class DisplayManager {
public:
    DisplayManager(LEDController& ledCtrl, uint16_t numLeds);

    void setActive(DisplayMode mode, bool active = true);
    void update();

    // Base Layer für Page setzen
    void setPageColors(const std::vector<CRGB>& colors);

private:
    LEDController& leds;
    uint16_t numLeds;
    std::vector<DisplayState> states;
    std::vector<CRGB> pageColors;

    // interne Variablen für Blink/Puls
    unsigned long lastToggle = 0;
    bool blinkState = false;
    float pulseBrightness = 0;
    float pulseStep = 5.0;

    DisplayMode getHighestActiveMode();
    void renderBlink(CRGB color, unsigned long intervalMs);
    void renderPulse(CRGB color, int cycleMs);
};

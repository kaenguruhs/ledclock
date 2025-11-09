#include <Arduino.h>
#include <FastLED.h>
#include "../lib/utils/LEDController.h"
#include "../lib/display/DisplayManager.h"
#include "../lib/network/NetworkManager.h"

#define LED_COUNT 83
#define LED_PIN D1

CRGB ledsArray[LED_COUNT];
LEDController ledController(ledsArray, LED_COUNT);
DisplayManager displayManager(ledController, LED_COUNT);
NetworkManager networkManager(ledController);

void setup() {
    Serial.begin(115200);
    FastLED.addLeds<WS2812, LED_PIN, GRB>(ledsArray, LED_COUNT);
    FastLED.setBrightness(150);

    networkManager.setup("ESP8266_Host");

    std::vector<CRGB> pageColors(LED_COUNT);
    fill_rainbow(pageColors.data(), LED_COUNT, 0);
    displayManager.setPageColors(pageColors);
}

void loop() {
    networkManager.handle();

    static unsigned long lastToggle = 0;
    static bool otaSim = false;
    if (millis() - lastToggle > 10000) {
        otaSim = !otaSim;
        displayManager.setActive(DisplayMode::OTA, otaSim);
        lastToggle = millis();
    }

    displayManager.update();
    delay(10);
}


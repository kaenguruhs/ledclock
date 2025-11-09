#pragma once
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiManager.h>
#include <ArduinoOTA.h>
#include "../utils/LEDController.h"
#include "../utils/EEPROMUtils.h"

class NetworkManager {
public:
    NetworkManager(LEDController& ledCtrl) : leds(ledCtrl) {}

    void setup(const char* hostname);
    void handle();

private:
    LEDController& leds;  // Referenz auf Controller
    bool otaPulsing = false;

    // MQTT-Parameter
    String mqttServer;
    String mqttUser;
    String mqttPassword;

    // interne Variablen für LED-Effekte
    uint8_t fadeValue = 0;
    int8_t fadeDelta = 5;
    float pulseBrightness = 0;
    float pulseStep = 5.0;
};

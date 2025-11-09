#include "NetworkManager.h"
#include "../../include/secrets.h"

void NetworkManager::setup(const char* hostname) {
    Serial.println("\n[WiFi] Starte Verbindung...");

    // LEDs initialisieren
    FastLED.addLeds<WS2812, D1, GRB>(new CRGB[0], 0); // nur Platzhalter, LEDs sind schon überled Controller
    FastLED.setBrightness(150);
    leds.clear();

    // EEPROM starten und MQTT-Parameter laden
    EEPROMUtils::begin();
    mqttServer   = EEPROMUtils::readString(0, 40);
    mqttUser     = EEPROMUtils::readString(50, 32);
    mqttPassword = EEPROMUtils::readString(100, 32);

    WiFiManager wm;
    WiFi.hostname(hostname);

    WiFiManagerParameter custom_mqtt_server("server", "MQTT Server", mqttServer.c_str(), 40);
    WiFiManagerParameter custom_mqtt_user("user", "MQTT User", mqttUser.c_str(), 32);
    WiFiManagerParameter custom_mqtt_password("pass", "MQTT Password", mqttPassword.c_str(), 32);

    wm.addParameter(&custom_mqtt_server);
    wm.addParameter(&custom_mqtt_user);
    wm.addParameter(&custom_mqtt_password);

    String apName = String(hostname) + "_setup";

    wm.setAPCallback([](WiFiManager* wm) {
        Serial.println("[WiFi] Access Point gestartet");
    });

    wm.setConfigPortalTimeout(180);

    Serial.println("[WiFi] Versuche Verbindung...");
    while (!WiFi.isConnected()) {
        if (wm.autoConnect(apName.c_str())) break;
        leds.fadeBlue(fadeValue, fadeDelta);
        delay(10);
    }

    Serial.print("[WiFi] Verbunden: ");
    Serial.println(WiFi.localIP());

    mqttServer   = custom_mqtt_server.getValue();
    mqttUser     = custom_mqtt_user.getValue();
    mqttPassword = custom_mqtt_password.getValue();

    EEPROMUtils::writeString(0, mqttServer);
    EEPROMUtils::writeString(50, mqttUser);
    EEPROMUtils::writeString(100, mqttPassword);

    ArduinoOTA.setHostname(hostname);
    ArduinoOTA.setPassword(OTA_PASSWORD);

    ArduinoOTA.onStart([this]() {
        Serial.println("[OTA] Update startet...");
        otaPulsing = true;
    });
    ArduinoOTA.onEnd([this]() {
        Serial.println("\n[OTA] Update fertig!");
        otaPulsing = false;
        leds.clear();
    });
    ArduinoOTA.onProgress([this](unsigned int progress, unsigned int total) {
        Serial.printf("[OTA] Fortschritt: %u%%\r", (progress / (total / 100)));
    });
    ArduinoOTA.onError([](ota_error_t error) {
        Serial.printf("[OTA] Fehler %u\n", error);
    });

    ArduinoOTA.begin();
    Serial.println("[OTA] Bereit");

    leds.clear();
}

void NetworkManager::handle() {
    ArduinoOTA.handle();
    if (otaPulsing) leds.pulseColor(CRGB::Red, pulseBrightness, pulseStep);
}

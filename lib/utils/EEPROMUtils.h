#pragma once

#include <Arduino.h>
#include <EEPROM.h>

class EEPROMUtils {
public:
    static void begin(int size = 512);
    static void writeString(int addr, const String &value);
    static String readString(int addr, int maxLength = 64);
    static void clear(int size = 512);
};

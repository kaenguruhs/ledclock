#include "EEPROMUtils.h"

void EEPROMUtils::begin(int size) {
    EEPROM.begin(size);
}

void EEPROMUtils::writeString(int addr, const String &value) {
    int len = value.length();
    if (len > 255) len = 255;
    EEPROM.write(addr, len);
    for (int i = 0; i < len; i++) {
        EEPROM.write(addr + 1 + i, value[i]);
    }
    EEPROM.commit();
}

String EEPROMUtils::readString(int addr, int maxLength) {
    int len = EEPROM.read(addr);
    if (len > maxLength) len = maxLength;
    char buf[len + 1];
    for (int i = 0; i < len; i++) {
        buf[i] = EEPROM.read(addr + 1 + i);
    }
    buf[len] = '\0';
    return String(buf);
}

void EEPROMUtils::clear(int size) {
    for (int i = 0; i < size; i++) EEPROM.write(i, 0);
    EEPROM.commit();
}

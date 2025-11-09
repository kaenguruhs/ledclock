#pragma once
#include <FastLED.h>

class Page {
public:
  virtual void setup(CRGB* leds) = 0;
  virtual void update(CRGB* leds) = 0;
};

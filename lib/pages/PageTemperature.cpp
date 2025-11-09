#include "Page.h"

class PageTemperature : public Page {
public:
  void setup(CRGB* leds) override {}
  void update(CRGB* leds) override {
    fill_solid(leds, 30, CRGB::Green);
  }
};

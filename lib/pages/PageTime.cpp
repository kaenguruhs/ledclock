#include "Page.h"

class PageTime : public Page {
public:
  void setup(CRGB* leds) override {}
  void update(CRGB* leds) override {
    fill_solid(leds, 30, CRGB::Blue);
  }
};

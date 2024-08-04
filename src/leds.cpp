#include "FastLED.h"
#define LED_PIN 14
#define NUM_LEDS 16
#define CURRENT_LIMIT 500
CRGB leds[NUM_LEDS];

byte hue = 0;
byte saturation = 0;
byte brightness = 100;

void show_color(byte h, byte s)
{
  for (int i = 0; i < NUM_LEDS; i++)
  {
    leds[i] = CHSV(h, s, 255);
  }
  FastLED.show();
}

void leds_init(void)
{
  FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setCorrection(TypicalLEDStrip);
  if (CURRENT_LIMIT > 0)
    FastLED.setMaxPowerInVoltsAndMilliamps(5, CURRENT_LIMIT);
  FastLED.setBrightness(brightness);
  FastLED.clear();
  show_color(hue, saturation);
  FastLED.show();
}
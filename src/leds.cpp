#include "leds.hpp"
#include "Arduino.h"

CRGB leds[NUM_LEDS];

byte hue = 0;
byte saturation = 0;
byte brightness = 100;

bool flag_blink = false;
unsigned long blink_timer;

int btn_led_brightness = 0;           // Текущая яркость (от 0 до 255)
int step_brightness = 4;           // Шаг изменения яркости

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
  show_color(220, saturation);
  FastLED.show();

  pinMode(BUT_LED_PIN, OUTPUT);
  digitalWrite(BUT_LED_PIN, HIGH);
}

void blink_but_led_delay(int d, byte count)
{
  for (byte i = 0; i < count; i++)
  {
    digitalWrite(BUT_LED_PIN, HIGH);
    delay(d);
    digitalWrite(BUT_LED_PIN, LOW);
    delay(d);
  }
}

void blink_but_led_async(int time){
  if (millis() - blink_timer > time){
     flag_blink = !flag_blink;
     digitalWrite(BUT_LED_PIN, flag_blink);
     blink_timer = millis();
  }

  // if (millis() - blink_timer >= 30) {
  //   blink_timer = millis();

  //   btn_led_brightness += step_brightness;

  //   if (btn_led_brightness <= 0 || btn_led_brightness >= 230) {
  //     step_brightness = -step_brightness;
  //   }
  //   digitalWrite(BUT_LED_PIN, btn_led_brightness);
  // }
}

void but_led_control(byte mode)
{
  digitalWrite(BUT_LED_PIN, mode);
}
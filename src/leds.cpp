#include "leds.hpp"
#include "Arduino.h"

CRGB leds[NUM_LEDS];

byte hue = 0;
byte saturation = 0;
byte brightness = 100;

bool flag_blink = false;
unsigned long blink_timer;

byte flag_on_off_led = 1;

byte flag_delay_leds = 0;
byte flag_switch_flash_dark = 1;
int flash_delay, dark_delay;
unsigned long flash_delay_timer, dark_delay_timer;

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

void blink_but_led_async(int time)
{
  if (millis() - blink_timer > time)
  {
    flag_blink = !flag_blink;
    digitalWrite(BUT_LED_PIN, flag_blink);
    blink_timer = millis();
  }
}

void but_led_control(byte mode)
{
  digitalWrite(BUT_LED_PIN, mode);
}

void delay_leds_timer(void)
{
  if (flag_delay_leds == 1)
  {
    if ((millis() - flash_delay_timer > flash_delay * 1000) && flag_switch_flash_dark)
    {
      setBrightness(0);
      flag_switch_flash_dark = !flag_switch_flash_dark;
      dark_delay_timer = millis();
    }

    if ((millis() - dark_delay_timer > dark_delay * 1000) && !flag_switch_flash_dark)
    {
      setBrightness(brightness);
      flag_switch_flash_dark = !flag_switch_flash_dark;
      flash_delay_timer = millis();
    }
  }
}

void setBrightness(byte val)
{
  FastLED.setBrightness(val);
  FastLED.show();
  flag_on_off_led = val==0 ? 0 : 1;
}
#ifndef LEDS_HPP
#define LEDS_HPP

#include "FastLED.h"

#define LED_PIN 14
#define BUT_LED_PIN 12
#define CURRENT_LIMIT 500
#define NUM_LEDS 16

void show_color(byte h, byte s);
void leds_init(void);
void blink_but_led_delay(int delay, byte count);
void blink_but_led_async(int time);
void but_led_control(byte mode);
void delay_leds_timer(void);
void setBrightness(byte val);

#endif //LEDS_HPP
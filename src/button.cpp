#include "WiFiManager.h"

#include "button.hpp"
#include "leds.hpp"

#define BTN_PIN 13
#include "EncButton.h"
Button btn(BTN_PIN);

extern WiFiManager wm;
bool switch_led = true;
bool step_flag = false;

void buttton()
{
    btn.tick();
 
    if (btn.step(1)){
        if (!step_flag) {
            blink_but_led_delay(200, 3);
            switch_led = !switch_led;
            step_flag = true;
        }
    }
    else if (btn.step(2))
    {
        blink_but_led_delay(200, 7);
        ESP.restart();
    }
    else if (btn.step(3))
    {
        blink_but_led_delay(500, 7);
        wm.resetSettings();
        ESP.restart();
    }

    if (btn.hold()) step_flag = false;

    if (switch_led)
        blink_but_led_async(1000);
    else if (!switch_led) but_led_control(0);
}

void buttton_init()
{
    // btn.setHoldTimeout(3000);
}
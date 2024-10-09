#include "Arduino.h"
#include "esp_camera.h"
#include <esp_system.h>

#include "camera.hpp"

bool first_error = false;
void camera_init(void)
{
    while (true)
    {

        camera_config_t config;
        config.ledc_channel = LEDC_CHANNEL_0;
        config.ledc_timer = LEDC_TIMER_0;
        config.pin_d0 = Y2_GPIO_NUM;
        config.pin_d1 = Y3_GPIO_NUM;
        config.pin_d2 = Y4_GPIO_NUM;
        config.pin_d3 = Y5_GPIO_NUM;
        config.pin_d4 = Y6_GPIO_NUM;
        config.pin_d5 = Y7_GPIO_NUM;
        config.pin_d6 = Y8_GPIO_NUM;
        config.pin_d7 = Y9_GPIO_NUM;
        config.pin_xclk = XCLK_GPIO_NUM;
        config.pin_pclk = PCLK_GPIO_NUM;
        config.pin_vsync = VSYNC_GPIO_NUM;
        config.pin_href = HREF_GPIO_NUM;
        config.pin_sccb_sda = SIOD_GPIO_NUM;
        config.pin_sccb_scl = SIOC_GPIO_NUM;
        config.pin_pwdn = PWDN_GPIO_NUM;
        config.pin_reset = RESET_GPIO_NUM;
        config.xclk_freq_hz = 20000000;
        config.frame_size = FRAMESIZE_UXGA;
        config.pixel_format = PIXFORMAT_JPEG; // for streaming
        config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
        config.fb_location = CAMERA_FB_IN_PSRAM;
        config.jpeg_quality = 12;
        config.fb_count = 1;

        if (config.pixel_format == PIXFORMAT_JPEG)
        {
            if (psramFound())
            {
                config.jpeg_quality = 10;
                config.fb_count = 2;
                config.grab_mode = CAMERA_GRAB_LATEST;
            }
        }

        // camera init
        esp_err_t err = esp_camera_init(&config);
        if (err != ESP_OK)
        {
            Serial.printf("Camera init failed with error 0x%x\n", err);
            if (!first_error)
            {
                esp_camera_deinit();
                delay(10);
                first_error = true;
                continue;
            }
            else
                return;
        }

        sensor_t *s = esp_camera_sensor_get();
        // initial sensors are flipped vertically and colors are a bit saturated
        if (s->id.PID == OV3660_PID)
        {
            s->set_vflip(s, 1);       // flip it back
            s->set_brightness(s, 1);  // up the brightness just a bit
            s->set_saturation(s, -2); // lower the saturation
        }

        // Setup LED FLash if LED pin is defined in camera_pins.h
#if defined(LED_GPIO_NUM)
        setupLedFlash(LED_GPIO_NUM);
#endif
        return;
    }
}

void setupLedFlash(int pin)
{
#if CONFIG_LED_ILLUMINATOR_ENABLED
    ledcSetup(LED_LEDC_CHANNEL, 5000, 8);
    ledcAttachPin(pin, LED_LEDC_CHANNEL);
#else
    log_i("LED flash is disabled -> CONFIG_LED_ILLUMINATOR_ENABLED = 0");
#endif
}

void camera_reinit(void)
{
    digitalWrite(PWDN_GPIO_NUM, 1); // off power camera
    delay(10);
    digitalWrite(PWDN_GPIO_NUM, 0); // on power camera

    esp_camera_deinit();
    delay(10);

    camera_init();
    delay(10);
}
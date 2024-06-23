#include "Arduino.h"
#include <SPIFFS.h>
#include <esp_system.h>

#include "esp_camera.h"
#include <WiFi.h>

#include "eeprom_func.hpp"
#include "serial.hpp"
#include "sensors.hpp"

#include "FastLED.h"
#define LED_PIN 14
#define NUM_LEDS 16
#define CURRENT_LIMIT 500
CRGB leds[NUM_LEDS];

#include "WiFiManager.h"
WiFiManager wm;

byte hue = 0;
byte saturation = 0;
byte brightness = 100;

String deviceName;
char chipid[13];

#define CAMERA_MODEL_AI_THINKER // Has PSRAM
#include "camera_pins.h"

// -------------- init functions
void startCameraServer();
void setupLedFlash(int pin);

void measure_sensors(void);

void show_color(void);

void camera_init(void);
void leds_init(void);
// --------------

void setup()
{
  uint64_t chip = ESP.getEfuseMac();
  snprintf(chipid, 13, "%04X%08X", (uint16_t)(chip >> 32), (uint32_t)chip);
  Serial.println(chipid);

  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println("HELLO!");

  eeprom_init();
  read_settings_eeprom();
  deviceName = readDeviceNameFromEEPROM();

  if (!SPIFFS.begin(true))
  {
    Serial.println("An error has occurred while mounting SPIFFS");
    return;
  }

  leds_init();

  sensors_init();

  camera_init();

  String name_ssid = "VIM_" + String(chipid);
  wm.setConfigPortalTimeout(120);
  wm.setConnectTimeout(20);
  wm.setHostname(name_ssid);
  while (!wm.autoConnect(name_ssid.c_str(), "password"))
  {
  }

  startCameraServer();

  Serial.print("Camera Ready! Use 'http://");
  Serial.print(WiFi.localIP());
  Serial.println("' to connect");

  show_all_settings();
}

void loop()
{
  show_color();
  serial_cmd();
}

void show_color()
{
  for (int i = 0; i < NUM_LEDS; i++)
  {
    leds[i] = CHSV(hue, saturation, 255);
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
  show_color();
  FastLED.show();
}

void camera_init(void)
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
    Serial.printf("Camera init failed with error 0x%x", err);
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
}
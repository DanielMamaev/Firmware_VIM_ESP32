#include "Arduino.h"
#include <SPIFFS.h>
#include <esp_system.h>

#include "esp_camera.h"
#include <WiFi.h>

#include "eeprom_func.hpp"
#include "serial.hpp"
#include "sensors.hpp"
#include "web_server.hpp"
#include "camera.hpp"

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


// -------------- init functions
void show_color(void);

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

  web_server_init();

  Serial.print("Camera Ready! Use 'http://");
  Serial.print(WiFi.localIP());
  Serial.println("' to connect");

  show_all_settings();
}

void loop()
{
  web_server_loop();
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


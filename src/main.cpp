#include "Arduino.h"
#include <SPIFFS.h>
#include <esp_system.h>

#include "esp_camera.h"
#include <WiFi.h>

#include "leds.hpp"
#include "eeprom_func.hpp"
#include "serial.hpp"
#include "sensors.hpp"
#include "web_server.hpp"
#include "camera.hpp"

#include "WiFiManager.h"
WiFiManager wm;

String deviceName;
char chipid[13];

#define BTN_PIN 13
#include "EncButton.h"
Button btn(BTN_PIN);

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
  but_led_control(255);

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

  byte wifi_power = 84;
  esp_err_t result = esp_wifi_set_max_tx_power(wifi_power);

  if (result == ESP_OK)
  {
    Serial.println("Wi-Fi powes succeed");
  }
  else if (result == ESP_ERR_WIFI_NOT_INIT)
  {
    Serial.println("WiFi is not initialized by esp_wifi_init");
  }
  else if (result == ESP_ERR_WIFI_NOT_STARTED)
  {
    Serial.println("WiFi is not started by esp_wifi_start");
  }
  but_led_control(0);
  btn.setHoldTimeout(3000);
  
}

void buttton()
{
  btn.tick();
  if (btn.read() == 0)
    blink_but_led_async(1500);
  else
    but_led_control(0);
  btn.getClicks();
  // один клик + удержание
  if (btn.step(1))
  {
    blink_but_led_delay(200, 5);
    ESP.restart();
  }

  // два клика + удержание
  if (btn.step(2))
  {
    blink_but_led_delay(400, 7);
    wm.resetSettings();
    ESP.restart();
  }
}

void loop()
{
  web_server_loop();
  serial_cmd();
  buttton();
}

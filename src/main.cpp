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
#include "button.hpp"

#include "WiFiManager.h"
WiFiManager wm;

String deviceName;
char chipid[13];

extern byte hue;
extern byte saturation;

void setup()
{
  uint64_t chip = ESP.getEfuseMac();
  snprintf(chipid, 13, "%04X%08X", (uint16_t)(chip >> 32), (uint32_t)chip);
  Serial.println(chipid);

  Serial.begin(115200);
  // Serial.setDebugOutput(true);
  Serial.println("HELLO!");

  eeprom_init();
  read_leds_params_eeprom();
  read_delay_leds_params();
  deviceName = readDeviceNameFromEEPROM();

  leds_init();
  but_led_control(255);

  sensors_init();

  String name_ssid = "VIM_" + String(chipid);
  
  wm.setConfigPortalTimeout(120);
  wm.setConnectTimeout(20);
  wm.setConnectRetries(3);
  wm.setCleanConnect(true);
  wm.setHostname(name_ssid);
  if (!wm.autoConnect(name_ssid.c_str(), "password"))
  {
    Serial.println("WiFi connection failed. Restarting...");
    Serial.flush();
    delay(500);
    ESP.restart();
  }
  
  web_server_init();

  Serial.print("Camera Ready! Use 'http://");
  Serial.print(WiFi.localIP());
  Serial.println("' to connect");

  // byte wifi_power = 84;
  // esp_wifi_set_max_tx_power(wifi_power);

  but_led_control(0);

  buttton_init();

  camera_init();

  show_all_settings();
  show_color(hue, saturation);
}

void loop()
{
  web_server_loop();
  serial_cmd();
  buttton();
  delay_leds_timer();
}

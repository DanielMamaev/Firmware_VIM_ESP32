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
  serial_cmd();
}




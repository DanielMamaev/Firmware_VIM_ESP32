#include "Arduino.h"
#include "FastLED.h"
#include <WiFi.h>
#include "WiFiManager.h"
#include "esp_camera.h"

#include "serial.hpp"
#include "eeprom_func.hpp"
#include "sensors.hpp"
#include "leds.hpp"

extern byte hue;
extern byte saturation;
extern byte brightness;

extern String deviceName;

extern WiFiManager wm;

extern char chipid[13];


void serial_cmd(void)
{
  String help = "\
  ip - show ip address\n\
  show_all - show all settings\n\
  reset_wifi - reset wifi settings\n\
  restart - restart\n\
  name [name] - set name device. For example - name qwerty\n\
  b[num] - set brightness 0-255. For example b100\n\
  h[num] - set hue 0-255. For example h100\n\
  s[num] - set saturation 0-255. For example s100\n\
  ";

  if (Serial.available())
  {
    String data = Serial.readString();
    Serial.println(data);

    if (data.equals("help"))
    {
      Serial.println(help);
    }
    else if (data.startsWith("name "))
    {
      data.replace("name ", "");
      deviceName = data;
      saveDeviceNameToEEPROM(deviceName);
    }
    else if (data.equals("show_all"))
    {
      show_all_settings();
    }
    else if (data.equals("ip"))
    {
      Serial.println(WiFi.localIP());
    }
    else if (data.equals("restart"))
    {
      ESP.restart();
    }
    else if (data.equals("reset_wifi"))
    {
      wm.resetSettings();
      ESP.restart();
    }
    else if (data.startsWith("b"))
    {
      data.replace("b", "");
      brightness = data.toInt();
      FastLED.setBrightness(brightness);
      FastLED.show();
    }
    else if (data.startsWith("h"))
    {
      data.replace("h", "");
      hue = data.toInt();
      FastLED.clear();
      show_color(hue, saturation);
    }
    else if (data.startsWith("s"))
    {
      data.replace("s", "");
      saturation = data.toInt();
      FastLED.clear();
      show_color(hue, saturation);
    }
    else {
      Serial.println("Invalid command");
    }

    save_settings_eeprom();
  }
}

void show_all_settings(void){
  Serial.print("IP - ");
  Serial.println(WiFi.localIP());
  Serial.println("Name - " + deviceName);
  Serial.println("ChipId - " + String(chipid));
  Serial.printf("Color: Hue - %d, Saturation - %d, Brightness - %d\n", hue, saturation, brightness);
  Serial.println("Temperature - " + String(get_temperature()));
  // sensor_t *s = esp_camera_sensor_get();
  // Serial.printf("Resolution - %d\n", s->status.framesize);
}

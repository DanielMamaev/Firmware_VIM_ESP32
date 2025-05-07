/*
0 - hue
1 - saturation
2 - brightness
10-19 - device name
20 - flag_delay_leds
21-24 - flash_delay
25-28 - dark_delay
*/

#include "Arduino.h"
#include "eeprom_func.hpp"

extern byte hue;
extern byte saturation;
extern byte brightness;

extern byte flag_delay_leds;
extern int flash_delay, dark_delay;

void eeprom_init(void)
{
  if (!EEPROM.begin(EEPROM_SIZE))
  {
    Serial.println("Failed to initialise EEPROM");
    delay(2000);
    ESP.restart();
  }
}

void save_leds_params_eeprom(void)
{
  EEPROM.write(0, hue);
  EEPROM.write(1, saturation);
  EEPROM.write(2, brightness);
  EEPROM.commit();
  delay(100);
}

void read_leds_params_eeprom(void)
{
  hue = EEPROM.read(0);
  saturation = EEPROM.read(1);
  brightness = EEPROM.read(2);
}

void save_delay_leds_params(void)
{
  EEPROM.write(20, flag_delay_leds);
  EEPROM.put(21, flash_delay);
  EEPROM.put(25, dark_delay);
  EEPROM.commit();
  delay(100);
}

void read_delay_leds_params(void)
{
  flag_delay_leds = EEPROM.read(20);
  EEPROM.get(21, flash_delay);
  EEPROM.get(25, dark_delay);
  delay(100);
}


void saveDeviceNameToEEPROM(String deviceName)
{
  // Сохраняем строку посимвольно.
  for (int i = 0; i < 10; i++)
  {
    if (i < deviceName.length())
    {
      EEPROM.write(10 + i, deviceName[i]);
    }
    else
    {
      EEPROM.write(10 + i, 0); // Записываем нулевые символы для окончания строки.
    }
  }

  // Коммитим изменения.
  EEPROM.commit();
  delay(100);
}

String readDeviceNameFromEEPROM(void)
{
  char deviceName[11];
  for (int i = 0; i < 10; i++)
  {
    deviceName[i] = EEPROM.read(10 + i);
  }
  deviceName[10] = '\0'; // Завершаем строку нулевым символом.

  return String(deviceName);
}

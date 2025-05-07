#ifndef EEPROM_FUNC_HPP
#define EEPROM_FUNC_HPP

#include "Arduino.h"
#include "EEPROM.h"

#define EEPROM_SIZE 64

void read_leds_params_eeprom(void);
void save_leds_params_eeprom(void);

void save_delay_leds_params(void);
void read_delay_leds_params(void);

String readDeviceNameFromEEPROM(void);
void saveDeviceNameToEEPROM(String);

void eeprom_init(void);

#endif //EEPROM_FUNC_HPP
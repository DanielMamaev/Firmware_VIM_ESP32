#ifndef SENSORS_HPP
#define SENSORS_HPP

#include "OneWire.h"
#include "DallasTemperature.h"
#define OW_PIN 15

void sensors_init(void);
float get_temperature(void);

#endif //SENSORS_HPP
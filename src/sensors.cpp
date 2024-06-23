#include "sensors.hpp"

OneWire oneWire(OW_PIN);
DallasTemperature sensors(&oneWire);

void sensors_init(void){
    sensors.begin();
}

float get_temperature(void)
{
  sensors.requestTemperatures();
  return sensors.getTempCByIndex(0);
}
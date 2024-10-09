#ifndef CAMERA_HPP
#define CAMERA_HPP

#define CAMERA_MODEL_AI_THINKER // Has PSRAM
#include "camera_index.h"
#include "camera_pins.h"

void setupLedFlash(int pin);

void camera_init(void);
void camera_reinit(void);

#endif //CAMERA_HPP
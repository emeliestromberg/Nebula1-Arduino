
#ifndef LEDSTRIP_H
#define LEDSTRIP_H

#include <FastLED.h>

#define NUM_LEDS 88
#define LED_PIN 12

void initLEDs();
void runLEDAnimation();
void turnAllBlue();

#endif


#ifndef LEDSTRIP_H
#define LEDSTRIP_H

#include <FastLED.h>

#define NUM_LEDS 88
#define LED_PIN 12

void initLEDs();

void waitingCaseOneRedMoving();

void randomPlayingColors();

void crashRed();

void turnAllGreen();

void turnAllBlue();

void blinkAllGreen();

#endif

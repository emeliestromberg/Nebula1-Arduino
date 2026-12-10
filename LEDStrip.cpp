#include "LEDStrip.h"

CRGB leds[NUM_LEDS];

int currentLED = 0;
int direction = 1;

unsigned long previousLEDTime = 0;
bool ledsOn = false;
bool redMode = false;
unsigned long crashStartTime = 0;

void initLEDs() {
    FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
    FastLED.setBrightness(100);
    FastLED.clear();
    FastLED.show();
}

void waitingCaseOneRedMoving() {

    unsigned long currentTime = millis();

    if (currentTime - previousLEDTime >= 50) {

        previousLEDTime = currentTime;
        FastLED.clear();
        leds[currentLED] = CRGB::DarkOrange;
        FastLED.show();
        currentLED += direction;

        // MOVES FROM FIRST LED TO LAST, AND THEN BACK AGAIN
        if (currentLED >= NUM_LEDS - 1) {
            direction = -1;
        }
        if (currentLED <= 0) {
            direction = 1;
        }
    }
}

void randomPlayingColors() {
    unsigned long currentTime = millis();

    if (currentTime - previousLEDTime >= 5) {

        previousLEDTime = currentTime;
        FastLED.clear();
        leds[currentLED] = CRGB::Blue;
        FastLED.show();
        currentLED += direction;

        // MOVES FROM FIRST LED TO LAST, AND THEN BACK AGAIN
        if (currentLED >= NUM_LEDS - 1) {
            direction = -1;
        }
        if (currentLED <= 0) {
            direction = 1;
        }
    }
}

void turnAllBlue() {
    fill_solid(leds, NUM_LEDS, CRGB::Blue);
    FastLED.show();
}
/*
void crashRed() {
    unsigned long currentTime = millis();

    if (currentTime - previousLEDTime >= 500) {
        previousLEDTime = currentTime;

        if (redMode) {
            randomPlayingColors();
            redMode = false;
        }
        else {
            fill_solid(leds, NUM_LEDS, CRGB::IndianRed);
            FastLED.show();
            redMode = true;
        }
    }
}
*/

void crashRed()  {
    unsigned long currentTime = millis();
    fill_solid(leds, NUM_LEDS, CRGB::Red);
    FastLED.show();

    if (currentTime - previousLEDTime >= 2000) {
        previousLEDTime = currentTime;
        turnAllBlue();
        FastLED.show();
    }
}

void turnAllGreen() {
    fill_solid(leds, NUM_LEDS, CRGB::Green);
   // nscale8(leds, NUM_LEDS, 25); 
    FastLED.show();
}

void blinkAllGreen() {
    unsigned long currentTime = millis();
    ledsOn = false;

    if (currentTime - previousLEDTime >= 50) {
        previousLEDTime = currentTime;
        ledsOn = !ledsOn;

        if (ledsOn) {
            turnAllGreen();
        } else {
            FastLED.clear();
            FastLED.show();
        } 
    }
}

#include "LEDStrip.h"

CRGB leds[NUM_LEDS];

int currentLED = 0;
int direction = 1;

unsigned long previousLEDTime = 0;
bool ledsOn = false;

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
        leds[currentLED] = CRGB::Red;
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

    if (currentTime - previousLEDTime >= 10) {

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

void turnAllRed()  {
    fill_solid(leds, NUM_LEDS, CRGB::IndianRed);
    FastLED.show();
}

void turnAllGreen() {
    fill_solid(leds, NUM_LEDS, CRGB::MediumSpringGreen);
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

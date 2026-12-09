#include "LEDStrip.h"

CRGB leds[NUM_LEDS];

int currentLED = 0;
int direction = 1;

unsigned long previousLEDTime = 0;
const unsigned long LEDInterval = 50;

void initLEDs() {
    FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
    FastLED.setBrightness(100);
    FastLED.clear();
    FastLED.show();
}

void runLEDAnimation() {

    unsigned long currentTime = millis();

    if (currentTime - previousLEDTime >= LEDInterval) {

        previousLEDTime = currentTime;

        FastLED.clear();

        leds[currentLED] = CRGB::Red;

        FastLED.show();

        currentLED += direction;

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

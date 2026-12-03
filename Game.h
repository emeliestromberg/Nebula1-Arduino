#ifndef Game_h
#define Game_h
#include <Arduino.h>
#include <CapacitiveSensor.h>
#include <Servo.h>
#include "StartStop.h"
#include "Display.h"

class Game {

public:

enum GameState{
  WAIT_FOR_START_BUTTON,
  CHECK_UFO_ON_PLATFORM,
  READY,
  PLAYING,
  GAME_OVER
};

  // Constructor
  Game();

  // Main functions
  void begin();
  void update();

private:

// USED FOR LIGHTS
const int ledPin1 = 12;


// USED FOR UFO TOUCH
int ufoWirePin = 4;
int ufoWireStateTouch;                     // kretsen för game wire. vid nudd sluts den och då blir state LOW
int lastUfoWireStateTouch = HIGH;           // öppen krets = no touch = HIGH
int hitCounter;
unsigned long prevTime = millis();

// USED FOR MOTORS
Servo continousServo;
int servoIsStill = 86;

// USED FOR GAME CONTROL            //this needs implementing
int startButtonPin = 7;
int buttonState;
int lastButtonState = HIGH;
bool ufoInAir = false;
bool startButtonWasPressed = false;

// START AND STOP CIRCUITS
int startStopPinA = 2;             //not used in game.cpp, just for readability
int startStopPinB = 8;            //not used in game.cpp, just for readability
int StartStopStateA;
int StartStopStateB;
int lastStartStopStateA;
int lastStartStopStateB;

StartStop startstop;


// DISPLAY
Display controlDisplay;
Display highScoreDisplay;

// PLAYER SCORE¨
int currentPlayerScore;
int highScore = 10;

GameState gamestate = WAIT_FOR_START_BUTTON;

// TRYING BUTTON 
int lastButtonReading = HIGH;
int stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 0;



};

#endif

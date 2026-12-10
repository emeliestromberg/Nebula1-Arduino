#ifndef Game_h
#define Game_h
#include <Arduino.h>
#include "StartStop.h"
#include "Display.h"
#include "LEDStrip.h"
#include "Speaker.h"
#include "CytronMotorDriver.h"

class Game {

public:

enum GameState{
  WAIT_FOR_START_BUTTON,
  CHECK_UFO_ON_PLATFORM,
  READY,
  PLAYING,
  GAME_OVER
};

enum GameOverState {
  STOP_EVERYTHING,
  NORMAL_FINISH,
  SAY_BYE,
  RESET_GAME
};


  // Constructor
  Game();

  // Main functions
  void begin();
  void update();


private:

// USED FOR UFO TOUCH
int ufoWirePin = 4;
int ufoWireStateTouch;                     // kretsen för game wire. vid nudd sluts den och då blir state LOW. (som för en button)
int lastUfoWireStateTouch = HIGH;           // öppen krets = no touch = HIGH
int hitCounter;
unsigned long prevTime = 0;

// USED FOR GAME CONTROL            //this needs implementing
int startButtonPin = 7;
int buttonState;
int lastButtonState = HIGH;
bool ufoInAir = false;
bool normalFinish = true;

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

// SOUND
Speaker speaker1;
Speaker speaker2;

// MOTOR
CytronMD motor;
unsigned long playingStartTime = 0;         // to delay motor 1 sec after start to not get tanlged in cords
unsigned long motorSlowDownTime = 0;        // to smoothly stop the motor
int slowDownStep = 0;

// PLAYER SCORE
int currentPlayerScore;
int highScore = 1000;

// GAME STATES
GameState gamestate = WAIT_FOR_START_BUTTON;
GameState lastGamestate = GAME_OVER;

GameOverState gameOverState = STOP_EVERYTHING;
unsigned long gameOverTimer = 0;


};

#endif

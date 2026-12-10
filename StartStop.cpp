#include "StartStop.h"
#include "Arduino.h"

StartStop::StartStop(int pinA, int pinB){
  startStopPinA = pinA;
  startStopPinB = pinB;

  startPin = -1;                    
  finishPin = -1;         

  lastStartPinState = LOW; 
  lastFinishPinState = HIGH;    
}

void StartStop::begin() {
  pinMode(startStopPinA, INPUT_PULLUP);
  pinMode(startStopPinB, INPUT_PULLUP);
}

bool StartStop::ufoIsOnPlatform() {

  // Läs av båda platformarna
  int stateA = digitalRead(startStopPinA);
  int stateB = digitalRead(startStopPinB);



  // UFO:t står på platta A
  if (stateA == LOW &&
      stateB == HIGH) {

    startPin = startStopPinA;
    finishPin = startStopPinB;

    // Spelet är redo att börja
    return true;
  }


  // UFO:t står på platta B
  else if (stateB == LOW &&
           stateA == HIGH) {

    startPin = startStopPinB;
    finishPin = startStopPinA;

    // Spelet är redo att börja
    return true;
  }


  // Ingen tydlig startposition hittades
  else {
    return false;
  }
}

void StartStop::prepareLiftDetection() {

    if (startPin != -1) {
        lastStartPinState = digitalRead(startPin);
    }
}


bool StartStop::ufoHasLifted() {

 if (startPin == -1) {
        return false;
    }

    int currentStartPinState = digitalRead(startPin);

    bool lifted = (lastStartPinState == LOW && currentStartPinState == HIGH);

    lastStartPinState = currentStartPinState;

    return lifted;
}

bool StartStop::isFinishReached() {

  if (finishPin == -1) {
    return false;
  }

  int currentFinishPinState = digitalRead(finishPin);

  // Detect when UFO reaches the finish platform
  if (currentFinishPinState == LOW && lastFinishPinState == HIGH) {

    lastFinishPinState = currentFinishPinState;
    return true;
  }

  lastFinishPinState = currentFinishPinState;

  return false;
}

int StartStop::getStartPin() {
    return startPin;
}


int StartStop::getFinishPin() {
    return finishPin;
}

void StartStop::motorSlowDown(CytronMD &motor, int &slowDownStep, int hitCounter, unsigned long &motorSlowDownTime){

    if (slowDownStep >= 4) {
        return;
    }

    if (slowDownStep == 0 || millis() - motorSlowDownTime >= 2000) {

        slowDownStep++;
        motorSlowDownTime = millis();

        if (hitCounter > 8) {
            motor.setSpeed(95 - slowDownStep * 20);
        }
        else if (hitCounter > 4) {
            motor.setSpeed(80 - slowDownStep * 15);
        }
        else if (hitCounter > 0) {
            motor.setSpeed(65 - slowDownStep * 10);
        }
        else {
            motor.setSpeed(0);
            slowDownStep = 4;
        }
    }

}

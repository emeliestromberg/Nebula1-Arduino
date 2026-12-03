#include "StartStop.h"
#include "Arduino.h"

StartStop::StartStop(int pinA, int pinB){
  startStopPinA = pinA;
  startStopPinB = pinB;
  pinMode(startStopPinA, INPUT_PULLUP);
  pinMode(startStopPinB, INPUT_PULLUP);

 
  startPin = -1;                    
  finishPin = -1;         

  lastStartPinState = LOW; 
  lastFinishPinState = HIGH;    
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



bool StartStop::ufoHasLifted() {

  if (startPin == -1) {
    return false;
  }

  int currentStartPinState = digitalRead(startPin);

  // Detect when UFO leaves the platform
  if (currentStartPinState == HIGH && lastStartPinState == LOW) {

    lastStartPinState = currentStartPinState;
    return true;
  }

  lastStartPinState = currentStartPinState;

  return false;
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

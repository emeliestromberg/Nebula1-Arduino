#ifndef StartStop_h
#define StartStop_h
#include "Arduino.h"


class StartStop{

  private:
    int startStopPinA;
    int startStopPinB;

    int startPin;
    int finishPin;

    int lastStartPinState;
    int lastFinishPinState;

    unsigned long currentTime = millis();

  public:
    StartStop(int pinA, int pinB);

    bool ufoIsOnPlatform();
    
    bool ufoHasLifted();

    bool isFinishReached();

    int getStartPin();

    int getFinishPin();

};

#endif




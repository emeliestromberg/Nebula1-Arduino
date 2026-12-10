#ifndef StartStop_h
#define StartStop_h
#include "Arduino.h"
#include "CytronMotorDriver.h"

class StartStop{

  private:
    int startStopPinA;
    int startStopPinB;

    int startPin;
    int finishPin;

    int lastStartPinState;
    int lastFinishPinState;


  public:
    StartStop(int pinA, int pinB);

    void begin();

    bool ufoIsOnPlatform();

    void prepareLiftDetection();
    
    bool ufoHasLifted();

    bool isFinishReached();

    int getStartPin();

    int getFinishPin();

    void motorSlowDown(CytronMD &motor, int &slowDownStep, int hitCounter, unsigned long &motorSlowDownTime);

};

#endif





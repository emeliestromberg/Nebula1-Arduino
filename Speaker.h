
#ifndef Speaker_h
#define Speaker_h

#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>


class Speaker {

  private:

  SoftwareSerial speakerSerial;
  DFRobotDFPlayerMini myDFPlayer;

  int start = 1;
  int finish = 2;
  int firstRandomSong = 3;
  int lastRandomSong = 9;
  int firstCrashSound = 10;
  int lastCrashSound = 11;

  public:

    // CONSTRUCTOR FOR CREATING SPEAKER OBJECT
    Speaker(int RX, int TX);

    // FUNCTIONS
    
    void startSound();
    
    void finishSound();

    void randomPlayingSong();

    void crashSound();

    void begin();

    void silence();
};

#endif

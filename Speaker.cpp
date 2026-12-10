
#include "Arduino.h"
#include "Speaker.h"


Speaker::Speaker(int RX, int TX)
    : speakerSerial(RX, TX){
}

void Speaker::startSound(){
  myDFPlayer.playMp3Folder(start);
}

void Speaker::finishSound(){
  myDFPlayer.playMp3Folder(finish);
}

void Speaker::randomPlayingSong(){
  int randomSong = random(firstRandomSong, lastRandomSong + 1);
  myDFPlayer.playMp3Folder(randomSong);
}

void Speaker::crashSound(){
  int randomCrash = random(firstCrashSound, lastCrashSound + 1);        // byt till forloop, random is not random
  myDFPlayer.playMp3Folder(randomCrash);
}

void Speaker::begin(){
  speakerSerial.begin(9600);

  if (!myDFPlayer.begin(speakerSerial)) {
    Serial.println("DFPlayer initialization failed!");
    return;
  }

  myDFPlayer.volume(20);
}

void Speaker::silence(){
  myDFPlayer.stop();
}

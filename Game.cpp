#include "Game.h"
#include "Arduino.h"



Game::Game() 
:   controlDisplay(0x27),
    highScoreDisplay(0x26),
    startstop(2, 8) {
}

void Game::begin() {

  // DEKLARERA PINS OCH OBJEKT
  pinMode(ledPin1, OUTPUT);
  pinMode(startButtonPin, INPUT_PULLUP);
  pinMode(ufoWirePin, INPUT_PULLUP);
  pinMode(ufoWireStateTouch, INPUT_PULLUP);
  continousServo.attach(9);
  continousServo.write(servoIsStill);
  controlDisplay.initiateDisplay();
  highScoreDisplay.initiateDisplay();
  Serial.begin(9600);
  Serial.println("Startup successfull bre");
  hitCounter = 0;
}


void Game::update() {
  // SIFFROR VI MÄTER
  unsigned long currentTime = millis();
  highScoreDisplay.printHighScore(highScore);

  switch(gamestate){

    case WAIT_FOR_START_BUTTON:
     buttonState = digitalRead(startButtonPin);
      controlDisplay.pressButtonMessage();      //loops until oblivion, change too bool type ish

      // Detect a new button press and reset game
      if (buttonState == LOW && lastButtonState == HIGH) {
        controlDisplay.resetTimer();
        hitCounter = 0;
        lastUfoWireStateTouch = HIGH;
        gamestate = CHECK_UFO_ON_PLATFORM;
        delay(10); // Simple button debounce
      }

      lastButtonState = buttonState;

    break;


    case CHECK_UFO_ON_PLATFORM:

      if(startstop.ufoIsOnPlatform()){
        gamestate = READY;
      }
      else{
        controlDisplay.ufoNotOnPlatformMessage();
      }

      break;

    case READY:
    controlDisplay.liftUfoToStartMessage();
    
      if(startstop.ufoHasLifted()){
        gamestate = PLAYING;
      }

      break;

    
    case PLAYING:
      controlDisplay.timer();
      ufoWireStateTouch = digitalRead(ufoWirePin);

      if(startstop.isFinishReached()){
        gamestate = GAME_OVER;
        break;
      }

        // TOUCH SENSOR. CONTROLS LIGHTS, NR OF HITS
      if(currentTime - prevTime > 200){        // vi checkar för nudd varje 0,2 sekunder
        
        if (ufoWireStateTouch == LOW && lastUfoWireStateTouch == HIGH) {                           // if det är en ny touch
          hitCounter++;                                            
          controlDisplay.printTimePenalty(hitCounter * 5);
          Serial.println("was a touch!");
          Serial.println(hitCounter);
        }
        else{
          digitalWrite(ledPin1, LOW);
        } 

        lastUfoWireStateTouch = ufoWireStateTouch;                    
        prevTime = currentTime;
      }

        // WHAT HAPPENS AT EVERY HIT
        if(hitCounter >= 4){
          continousServo.write(100);
          // light up led strip at random
          // play sounds at random
                
        }
        else if(hitCounter == 0){
          continousServo.write(92);
        }
        else if(hitCounter == 1){
          continousServo.write(94);
        }
        else if(hitCounter == 2){
          continousServo.write(96);
        }
        else if(hitCounter == 3){
          continousServo.write(98);
        } 

      break;

    case GAME_OVER:
      // STOP EVERYTHING
      controlDisplay.stopTimer();
      continousServo.write(servoIsStill);
      digitalWrite(ledPin1, LOW);

      // PRINT MESSAGES ON DISPLAY
      currentPlayerScore = controlDisplay.getPlayerTime() + hitCounter * 5;
      controlDisplay.PlayerScoreMessage(currentPlayerScore);
      delay(5000);

      if(currentPlayerScore < highScore){
        highScore = currentPlayerScore;
        controlDisplay.newHighScoreMessage();
        delay(5000);
      }
      else{
        controlDisplay.thanksForPlayingMessage();
        delay(5000);
      }

      // RESET GAME FOR NEW PLAYER
      gamestate = WAIT_FOR_START_BUTTON;

      break;


  }
}

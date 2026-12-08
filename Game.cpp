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

  continousServo.attach(9);                     //change with motor
  continousServo.write(servoIsStill);           // change with motor

  controlDisplay.initiateDisplay();
  highScoreDisplay.initiateDisplay();
  highScoreDisplay.printHighScore(highScore);
  hitCounter = 0;

  lastButtonState = HIGH;
    lastUfoWireStateTouch = HIGH;
    prevTime = millis();
}


void Game::update() {
  // SIFFROR VI MÄTER
  unsigned long currentTime = millis();
  bool stateChanged = (gamestate != lastGamestate);

  switch(gamestate){

    case WAIT_FOR_START_BUTTON:
     buttonState = digitalRead(startButtonPin);

      // Make sure press button display only is shown once
      if (stateChanged) {
          controlDisplay.pressButtonMessage();
          lastGamestate = gamestate;
      }

      // Detect a new button press and reset game
      if (buttonState == LOW && lastButtonState == HIGH) {
        gamestate = CHECK_UFO_ON_PLATFORM;
        delay(10); // Simple button debounce
      }

      lastButtonState = buttonState;

    break;


    case CHECK_UFO_ON_PLATFORM:

      if(startstop.ufoIsOnPlatform()){
        startstop.prepareLiftDetection();
        gamestate = READY;
      }
      else{
        if(stateChanged){
        controlDisplay.ufoNotOnPlatformMessage();
        lastGamestate = gamestate;
        }
      }

      break;

    case READY:

      if (stateChanged) {
        controlDisplay.liftUfoToStartMessage();
        lastGamestate = gamestate;
      }

      if(startstop.ufoHasLifted()){
        gamestate = PLAYING;
      }

      break;

    
    case PLAYING:
      controlDisplay.timer();
      ufoWireStateTouch = digitalRead(ufoWirePin);
      buttonState = digitalRead(startButtonPin);

 // Check if start button is pressed while playing, go to game over and restart
    if (buttonState == LOW && lastButtonState == HIGH) {
        resetButtonPress = true;
        gamestate = GAME_OVER;
        lastButtonState = buttonState;
        delay(10); // Debounce
        break;
    }
      lastButtonState = buttonState;

      if(startstop.isFinishReached()){
        resetButtonPress = false;
        gamestate = GAME_OVER;
        break;
      }

        // TOUCH SENSOR. CONTROLS LIGHTS, NR OF HITS
      if(currentTime - prevTime > 200){        // vi checkar för nudd varje 0,2 sekunder
        
        if (ufoWireStateTouch == LOW && lastUfoWireStateTouch == HIGH) {                           // if det är en ny touch
          hitCounter++;                                            
          controlDisplay.printTimePenalty(hitCounter * 5);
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

      if(!resetButtonPress){  // NORMAL FINISH  
       
        // PRINT MESSAGES ON DISPLAY
        currentPlayerScore = controlDisplay.getPlayerTime() + hitCounter * 5;
        controlDisplay.PlayerScoreMessage(currentPlayerScore);
        delay(3000);

        if(currentPlayerScore < highScore){
          highScore = currentPlayerScore;
          highScoreDisplay.printHighScore(highScore);
          controlDisplay.newHighScoreMessage();
          delay(3000);
        }
        else{
          controlDisplay.thanksForPlayingMessage();
          delay(3000);
        }

      }

        // RESET GAME FOR NEW PLAYER
        resetButtonPress = false;
        controlDisplay.resetTimer();
        lastUfoWireStateTouch = HIGH;
        hitCounter = 0;
        prevTime = millis();
        gamestate = WAIT_FOR_START_BUTTON;



      break;

  }

}

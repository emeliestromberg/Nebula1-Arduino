#include "Game.h"
#include "Arduino.h"



Game::Game() 

    // CREATE OBJECTS
:   controlDisplay(0x26, 16, 2),
    highScoreDisplay(0x27, 8, 1),
    startstop(2, 8),
    speaker1(10, 11),
    speaker2(9,13),
    motor(PWM_DIR, 5, 6)
    {
}

void Game::begin() {

  // DEFINE PINS
  pinMode(startButtonPin, INPUT_PULLUP);
  pinMode(ufoWirePin, INPUT_PULLUP);

  // INITIATE DISPLAYS, LIGHTS, SPEAKERS
  controlDisplay.initiateDisplay();
  highScoreDisplay.initiateDisplay();
  highScoreDisplay.printHighScore(highScore);
  initLEDs();
  speaker1.begin();
  speaker2.begin();
  startstop.begin();

  // RESET GAME CPNTROLERS FOR SAFETY           //måste de stå här om de finns i headerfilen som privata attribut?
  hitCounter = 0;
  lastButtonState = HIGH;
  lastUfoWireStateTouch = HIGH;
  prevTime = millis();
}


void Game::update() {
  // För att hålla tiden och hålla reda på om vi har gått in i ett nytt gamestate
  unsigned long currentTime = millis();
  bool stateChanged = (gamestate != lastGamestate);

  switch(gamestate){

    case WAIT_FOR_START_BUTTON:

      buttonState = digitalRead(startButtonPin);
      waitingCaseOneRedMoving();

      // Make sure message only is writes once
      if (stateChanged) {
          controlDisplay.pressButtonMessage();
          lastGamestate = gamestate;
      }

      // Detect a new button press
      if (buttonState == LOW && lastButtonState == HIGH) {
        gamestate = CHECK_UFO_ON_PLATFORM;  
      }
      lastButtonState = buttonState;
    break;


    case CHECK_UFO_ON_PLATFORM:

      if(startstop.ufoIsOnPlatform()){
        gamestate = READY;
      }
      else{ 
        // Make sure message only is writes once
        if(stateChanged){
        controlDisplay.ufoNotOnPlatformMessage();
        lastGamestate = gamestate;
        }
      }
      break;


    case READY:

      // Make sure message only is writes once
      if (stateChanged) {
        controlDisplay.liftUfoToStartMessage();
        lastGamestate = gamestate;
      }

      if(startstop.ufoHasLifted()){
        gamestate = PLAYING;
      }
      break;

    
    case PLAYING:

      // HAPPENS ONE TIME 
      if (stateChanged) {
        playingStartTime = millis();
        lastGamestate = gamestate;
      }

      // READ HIT AND START BUTTON & PRINT TIME TO DISPLAY & START LIGHTS & START MOTOR
      ufoWireStateTouch = digitalRead(ufoWirePin);
      buttonState = digitalRead(startButtonPin);
      controlDisplay.timer();
      turnAllBlue();
      if (millis() - playingStartTime >= 500) {
        motor.setSpeed(50);
      }


      // CHECK FOR HIT
      if(currentTime - prevTime > 50){        // vi checkar för nudd varje 0,05 sekunder
        
        if (ufoWireStateTouch == LOW && lastUfoWireStateTouch == HIGH) {            // if det är en ny touch
          hitCounter++;                                            
          controlDisplay.printTimePenalty(hitCounter * 10);
          crashRed();
        }

        lastUfoWireStateTouch = ufoWireStateTouch;                    
        prevTime = currentTime;
      }

      // WHAT HAPPENS AT EVERY HIT
      if(hitCounter > 8){
        motor.setSpeed(95);
      }
      else if(hitCounter > 4 && hitCounter <= 8){
        motor.setSpeed(80);
      }
      else if(hitCounter > 0 && hitCounter <= 4){
        motor.setSpeed(65);
      }

      // PLAYER REACHES FINISH
      if(startstop.isFinishReached()){
        normalFinish = true;
        gamestate = GAME_OVER;
        break;
      }

      // START BUTTON IS PRESSED FOR MANUAL GAME RESET
      if (buttonState == LOW && lastButtonState == HIGH) {
        normalFinish = false;
        gamestate = GAME_OVER;
        lastButtonState = buttonState;       
      }
      lastButtonState = buttonState;

      break;


    case GAME_OVER:

    // Runs once when entering GAME_OVER
    if (stateChanged) {
        motorSlowDownTime = millis();
        slowDownStep = 0;
        lastGamestate = gamestate;
    }

    // Runs continuously throughout GAME_OVER
    startstop.motorSlowDown(motor, slowDownStep, hitCounter, motorSlowDownTime);
    

      switch (gameOverState) {

        case STOP_EVERYTHING:
          if (stateChanged) {
            controlDisplay.stopTimer();
            motorSlowDownTime = millis();
            slowDownStep = 0;
            lastGamestate = gamestate;
          }

          startstop.motorSlowDown(motor, slowDownStep, hitCounter, motorSlowDownTime);

          if(normalFinish){
            currentPlayerScore = controlDisplay.getPlayerTime() + hitCounter * 10;
            controlDisplay.PlayerScoreMessage(currentPlayerScore);
            gameOverTimer = currentTime;
            gameOverState = NORMAL_FINISH;
          }
          else{  // Manual reset by pressing start button during PLAYING
            gameOverState = RESET_GAME;
          }
          break;

          case NORMAL_FINISH:
          turnAllGreen();

          if (currentTime - gameOverTimer > 5000) {    // Shows player score for 5 sec
            if (currentPlayerScore < highScore) {
              highScore = currentPlayerScore;
              highScoreDisplay.printHighScore(highScore);
              controlDisplay.newHighScoreMessage();
            }
            else {
              controlDisplay.thanksForPlayingMessage();
            }
            gameOverTimer = currentTime;
            gameOverState = SAY_BYE;
          }
          break;

          case SAY_BYE:

            if (currentTime - gameOverTimer > 3000) {  // Shows high score or thank you for 2.5 sec
              gameOverState = RESET_GAME;
            }
          break;

        case RESET_GAME:

          slowDownStep = 0;
          controlDisplay.resetTimer();
          lastUfoWireStateTouch = HIGH;
          hitCounter = 0;
          prevTime = currentTime;
          normalFinish = true;
          gamestate = WAIT_FOR_START_BUTTON;
          gameOverState = STOP_EVERYTHING;

          break;
      }

      break;
  }

}




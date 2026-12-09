#include "Game.h"
#include "Arduino.h"



Game::Game() 

    // CREATE OBJECTS
:   controlDisplay(0x27),
    highScoreDisplay(0x26),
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
        speaker1.startSound();
        gamestate = CHECK_UFO_ON_PLATFORM;                          //här tog jag bort en debounce, om det behöver felsökas sen
      }
      lastButtonState = buttonState;
    break;


    case CHECK_UFO_ON_PLATFORM:

      if(startstop.ufoIsOnPlatform()){
        startstop.prepareLiftDetection();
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

      // START EVERYTHING MADAFAKA          //satte in en state change men ej testat koden efter, kolla här vid felsökning
      if (stateChanged) {
        motor.setSpeed(70);
        speaker1.randomPlayingSong();
        randomPlayingColors();
        controlDisplay.timer();
        lastGamestate = gamestate;
      }

      // READ HIT AND START BUTTON
      ufoWireStateTouch = digitalRead(ufoWirePin);
      buttonState = digitalRead(startButtonPin);

      // CHECK FOR HIT
      if(currentTime - prevTime > 200){        // vi checkar för nudd varje 0,2 sekunder
        
        if (ufoWireStateTouch == LOW && lastUfoWireStateTouch == HIGH) {            // if det är en ny touch
          hitCounter++;                                            
          controlDisplay.printTimePenalty(hitCounter * 5);
          speaker2.crashSound();
          turnAllRed();
        }

        randomPlayingColors();
        lastUfoWireStateTouch = ufoWireStateTouch;                    
        prevTime = currentTime;
      }

      // WHAT HAPPENS AT EVERY HIT
      if(hitCounter >= 3){
        motor.setSpeed(140);
      }
      else if(hitCounter == 1){
        motor.setSpeed(90);
      }
      else if(hitCounter == 2){
        motor.setSpeed(110);
      }

      // PLAYER REACHES FINISH
      if(startstop.isFinishReached()){
        speaker1.finishSound();
        normalFinish = true;
        gamestate = GAME_OVER;
        break;
      }

      // START BUTTON IS PRESSED FOR MANUAL GAME RESET
      if (buttonState == LOW && lastButtonState == HIGH) {
        speaker1.silence();
        normalFinish = false;
        gamestate = GAME_OVER;
        lastButtonState = buttonState;        //här tog jag bort en debounce, om det behöver felsökas sen
      }
      lastButtonState = buttonState;

      break;


    case GAME_OVER:

      switch (gameOverState) {

        case STOP_EVERYTHING:
          controlDisplay.stopTimer();
          motor.setSpeed(0);
          lastGamestate = gamestate;

          if(normalFinish){
            currentPlayerScore = controlDisplay.getPlayerTime() + hitCounter * 5;
            controlDisplay.PlayerScoreMessage(currentPlayerScore);
            gameOverTimer = currentTime;
            gameOverState = NORMAL_FINISH;
          }
          else{  // Manual reset by pressing start button during PLAYING
            gameOverState = RESET_GAME;
          }
          break;

          case NORMAL_FINISH:

          blinkAllGreen();

          if (currentTime - gameOverTimer > 3000) {    // Shows player score for 3 sec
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
      
            turnAllGreen(); 
            if (currentTime - gameOverTimer > 2500) {  // Shows high score or thank you for 2.5 sec
              gameOverState = RESET_GAME;
            }
          break;

        case RESET_GAME:
        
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

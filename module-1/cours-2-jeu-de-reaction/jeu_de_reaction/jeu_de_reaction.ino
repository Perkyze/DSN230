#include <Adafruit_CircuitPlayground.h>

// =====================================================
// SETTINGS
// =====================================================

const int MAX_STRIKES = 3;
const int MAX_ROUNDS = 20;

// Difficulty
const unsigned long START_REACTION_TIME = 900;
const unsigned long MIN_REACTION_TIME = 400;

const unsigned long START_RED_TIME = 800;
const unsigned long MIN_RED_TIME = 450;

// Random wait before each challenge
const unsigned long MIN_WAIT = 300;
const unsigned long MAX_WAIT = 1100;

// Sound level:
// 0 = OFF
// 1 = quiet / short
// 2 = normal
// 3 = stronger / longer
int SOUND_LEVEL = 2;

// LED positions
const int LEFT_LED = 2;
const int RIGHT_LED = 7;

// =====================================================
// VARIABLES
// =====================================================

int strikes = 0;
int score = 0;
int roundsPlayed = 0;

bool paused = false;
bool restartRequested = false;

// =====================================================
// SETUP
// =====================================================

void setup() {

  CircuitPlayground.begin();

  randomSeed(analogRead(A0));

  // Startup animation
  for (int i = 0; i < 10; i++) {
    CircuitPlayground.setPixelColor(i, 0, 0, 255);
    delay(60);
  }

  CircuitPlayground.clearPixels();

  delay(500);

  startGame();
}

// =====================================================
// LOOP
// =====================================================

void loop() {
  // Game runs inside startGame()
}

// =====================================================
// START / RESTART GAME
// =====================================================

void startGame() {

  strikes = 0;
  score = 0;
  roundsPlayed = 0;
  paused = false;
  restartRequested = false;

  while (
    strikes < MAX_STRIKES &&
    roundsPlayed < MAX_ROUNDS
  ) {

    CircuitPlayground.clearPixels();

    // Random delay before challenge
    smartDelay(random(MIN_WAIT, MAX_WAIT));

    if (restartRequested) {
      restartGame();
      return;
    }

    int challenge = random(0, 4);

    /*
      0 = GREEN LEFT
      1 = GREEN RIGHT
      2 = RED LEFT
      3 = RED RIGHT
    */

    bool success = playRound(challenge);

    if (restartRequested) {
      restartGame();
      return;
    }

    roundsPlayed++;

    if (success) {

      score++;

      flashCorrect();

    } else {

      strikes++;

      flashWrong();
    }

    smartDelay(180);

    if (restartRequested) {
      restartGame();
      return;
    }
  }

  gameOver();
}

// =====================================================
// PLAY ONE ROUND
// =====================================================

bool playRound(int challenge) {

  // Difficulty increases each round
  unsigned long reactionTime = getReactionTime();
  unsigned long redTime = getRedTime();

  // ---------------------------------------------------
  // GREEN LEFT
  // ---------------------------------------------------

  if (challenge == 0) {

    CircuitPlayground.setPixelColor(
      LEFT_LED,
      0,
      255,
      0
    );

    unsigned long startTime = millis();

    while (millis() - startTime < reactionTime) {

      checkPauseAndRestart();

      if (restartRequested) {
        CircuitPlayground.clearPixels();
        return false;
      }

      if (paused) {
        startTime = millis();
        continue;
      }

      // Pressing both is handled separately
      if (
        CircuitPlayground.leftButton() &&
        CircuitPlayground.rightButton()
      ) {
        continue;
      }

      // Correct
      if (CircuitPlayground.leftButton()) {

        waitForButtonRelease();

        CircuitPlayground.clearPixels();

        return true;
      }

      // Wrong
      if (CircuitPlayground.rightButton()) {

        waitForButtonRelease();

        CircuitPlayground.clearPixels();

        return false;
      }
    }

    CircuitPlayground.clearPixels();

    // Too slow
    return false;
  }

  // ---------------------------------------------------
  // GREEN RIGHT
  // ---------------------------------------------------

  else if (challenge == 1) {

    CircuitPlayground.setPixelColor(
      RIGHT_LED,
      0,
      255,
      0
    );

    unsigned long startTime = millis();

    while (millis() - startTime < reactionTime) {

      checkPauseAndRestart();

      if (restartRequested) {
        CircuitPlayground.clearPixels();
        return false;
      }

      if (paused) {
        startTime = millis();
        continue;
      }

      if (
        CircuitPlayground.leftButton() &&
        CircuitPlayground.rightButton()
      ) {
        continue;
      }

      // Correct
      if (CircuitPlayground.rightButton()) {

        waitForButtonRelease();

        CircuitPlayground.clearPixels();

        return true;
      }

      // Wrong
      if (CircuitPlayground.leftButton()) {

        waitForButtonRelease();

        CircuitPlayground.clearPixels();

        return false;
      }
    }

    CircuitPlayground.clearPixels();

    return false;
  }

  // ---------------------------------------------------
  // RED LEFT
  // ---------------------------------------------------

  else if (challenge == 2) {

    CircuitPlayground.setPixelColor(
      LEFT_LED,
      255,
      0,
      0
    );

    unsigned long startTime = millis();

    while (millis() - startTime < redTime) {

      checkPauseAndRestart();

      if (restartRequested) {
        CircuitPlayground.clearPixels();
        return false;
      }

      if (paused) {
        startTime = millis();
        continue;
      }

      if (
        CircuitPlayground.leftButton() &&
        CircuitPlayground.rightButton()
      ) {
        continue;
      }

      // Any button during red = fail
      if (
        CircuitPlayground.leftButton() ||
        CircuitPlayground.rightButton()
      ) {

        waitForButtonRelease();

        CircuitPlayground.clearPixels();

        return false;
      }
    }

    CircuitPlayground.clearPixels();

    return true;
  }

  // ---------------------------------------------------
  // RED RIGHT
  // ---------------------------------------------------

  else {

    CircuitPlayground.setPixelColor(
      RIGHT_LED,
      255,
      0,
      0
    );

    unsigned long startTime = millis();

    while (millis() - startTime < redTime) {

      checkPauseAndRestart();

      if (restartRequested) {
        CircuitPlayground.clearPixels();
        return false;
      }

      if (paused) {
        startTime = millis();
        continue;
      }

      if (
        CircuitPlayground.leftButton() &&
        CircuitPlayground.rightButton()
      ) {
        continue;
      }

      // Any button during red = fail
      if (
        CircuitPlayground.leftButton() ||
        CircuitPlayground.rightButton()
      ) {

        waitForButtonRelease();

        CircuitPlayground.clearPixels();

        return false;
      }
    }

    CircuitPlayground.clearPixels();

    return true;
  }
}

// =====================================================
// DIFFICULTY
// =====================================================

unsigned long getReactionTime() {

  /*
    Gets progressively harder.

    Round 1  ≈ 900ms
    Round 10 ≈ 650ms
    Round 20 ≈ 400ms
  */

  float progress =
    (float)roundsPlayed /
    (MAX_ROUNDS - 1);

  unsigned long reactionTime =
    START_REACTION_TIME -
    (
      progress *
      (START_REACTION_TIME - MIN_REACTION_TIME)
    );

  return reactionTime;
}

unsigned long getRedTime() {

  float progress =
    (float)roundsPlayed /
    (MAX_ROUNDS - 1);

  unsigned long redTime =
    START_RED_TIME -
    (
      progress *
      (START_RED_TIME - MIN_RED_TIME)
    );

  return redTime;
}

// =====================================================
// PAUSE / RESTART CONTROLS
// =====================================================

void checkPauseAndRestart() {

  // Both buttons need to be pressed together
  if (
    CircuitPlayground.leftButton() &&
    CircuitPlayground.rightButton()
  ) {

    unsigned long holdStart = millis();

    bool pauseTriggered = false;

    while (
      CircuitPlayground.leftButton() &&
      CircuitPlayground.rightButton()
    ) {

      unsigned long holdTime =
        millis() - holdStart;

      // -----------------------------------------------
      // 1 SECOND = PAUSE / UNPAUSE
      // -----------------------------------------------

      if (
        holdTime >= 1000 &&
        !pauseTriggered
      ) {

        pauseTriggered = true;

        paused = !paused;

        showPauseAnimation();
      }

      // -----------------------------------------------
      // 5 SECONDS = RESTART
      // -----------------------------------------------

      if (holdTime >= 5000) {

        restartRequested = true;

        restartAnimation();

        waitForButtonRelease();

        return;
      }

      delay(10);
    }

    // Prevent the release from counting as gameplay input
    delay(100);
  }

  // ---------------------------------------------------
  // WAIT WHILE PAUSED
  // ---------------------------------------------------

  while (paused && !restartRequested) {

    showPausedState();

    if (
      CircuitPlayground.leftButton() &&
      CircuitPlayground.rightButton()
    ) {

      unsigned long holdStart = millis();

      bool unpauseTriggered = false;

      while (
        CircuitPlayground.leftButton() &&
        CircuitPlayground.rightButton()
      ) {

        unsigned long holdTime =
          millis() - holdStart;

        // Hold 1 sec = unpause
        if (
          holdTime >= 1000 &&
          !unpauseTriggered
        ) {

          unpauseTriggered = true;

          paused = false;

          showPauseAnimation();
        }

        // Hold 5 sec = restart
        if (holdTime >= 5000) {

          restartRequested = true;

          restartAnimation();

          waitForButtonRelease();

          return;
        }

        delay(10);
      }

      delay(100);
    }

    delay(20);
  }
}

// =====================================================
// SMART DELAY
// Allows pause/restart even between rounds
// =====================================================

void smartDelay(unsigned long duration) {

  unsigned long startTime = millis();

  while (millis() - startTime < duration) {

    checkPauseAndRestart();

    if (restartRequested) {
      return;
    }

    delay(10);
  }
}

// =====================================================
// PAUSE ANIMATIONS
// =====================================================

void showPauseAnimation() {

  CircuitPlayground.clearPixels();

  // Yellow animation
  for (int i = 0; i < 10; i++) {

    CircuitPlayground.setPixelColor(
      i,
      255,
      120,
      0
    );

    delay(30);
  }

  playSound(500, 60);

  delay(100);

  CircuitPlayground.clearPixels();
}

void showPausedState() {

  CircuitPlayground.clearPixels();

  // Two yellow LEDs indicate pause
  CircuitPlayground.setPixelColor(
    3,
    255,
    100,
    0
  );

  CircuitPlayground.setPixelColor(
    6,
    255,
    100,
    0
  );
}

// =====================================================
// CORRECT / WRONG FEEDBACK
// =====================================================

void flashCorrect() {

  for (int i = 0; i < 10; i++) {

    CircuitPlayground.setPixelColor(
      i,
      0,
      255,
      0
    );
  }

  playSound(900, 60);

  delay(80);

  CircuitPlayground.clearPixels();
}

void flashWrong() {

  for (int j = 0; j < 2; j++) {

    for (int i = 0; i < 10; i++) {

      CircuitPlayground.setPixelColor(
        i,
        255,
        0,
        0
      );
    }

    playSound(180, 90);

    delay(100);

    CircuitPlayground.clearPixels();

    delay(70);
  }
}

// =====================================================
// SOUND
// =====================================================

void playSound(
  int frequency,
  int baseDuration
) {

  if (SOUND_LEVEL <= 0) {
    return;
  }

  int duration = baseDuration;

  if (SOUND_LEVEL == 1) {
    duration = baseDuration / 2;
  }

  else if (SOUND_LEVEL == 2) {
    duration = baseDuration;
  }

  else if (SOUND_LEVEL >= 3) {
    duration = baseDuration * 2;
  }

  CircuitPlayground.playTone(
    frequency,
    duration
  );
}

// =====================================================
// GAME OVER
// =====================================================

void gameOver() {

  CircuitPlayground.clearPixels();

  for (int i = 0; i < 3; i++) {

    for (int led = 0; led < 10; led++) {

      CircuitPlayground.setPixelColor(
        led,
        255,
        0,
        0
      );
    }

    playSound(150, 80);

    delay(120);

    CircuitPlayground.clearPixels();

    delay(100);
  }

  delay(500);

  showScore();
}

// =====================================================
// SCORE
// =====================================================

void showScore() {

  CircuitPlayground.clearPixels();

  int ledsToLight = round(
    ((float)score / MAX_ROUNDS) * 10.0
  );

  // Score animation
  for (int i = 0; i < ledsToLight; i++) {

    CircuitPlayground.setPixelColor(
      i,
      0,
      255,
      0
    );

    playSound(
      400 + (i * 80),
      50
    );

    delay(150);
  }

  // Perfect score
  if (score == MAX_ROUNDS) {

    delay(300);

    for (int animation = 0;
         animation < 3;
         animation++) {

      for (int i = 0; i < 10; i++) {

        CircuitPlayground.setPixelColor(
          i,
          255,
          255,
          0
        );

        delay(30);
      }

      CircuitPlayground.clearPixels();
    }

    for (int i = 0; i < 10; i++) {

      CircuitPlayground.setPixelColor(
        i,
        0,
        255,
        0
      );
    }
  }

  // Show score for 5 seconds
  smartDelay(5000);

  if (restartRequested) {
    restartGame();
    return;
  }

  CircuitPlayground.clearPixels();

  smartDelay(700);

  startGame();
}

// =====================================================
// RESTART
// =====================================================

void restartGame() {

  CircuitPlayground.clearPixels();

  restartRequested = false;
  paused = false;

  delay(300);

  startGame();
}

void restartAnimation() {

  CircuitPlayground.clearPixels();

  // Blue spinning animation
  for (int round = 0; round < 2; round++) {

    for (int i = 0; i < 10; i++) {

      CircuitPlayground.clearPixels();

      CircuitPlayground.setPixelColor(
        i,
        0,
        100,
        255
      );

      delay(40);
    }
  }

  playSound(700, 80);

  CircuitPlayground.clearPixels();
}

// =====================================================
// BUTTON HELPER
// =====================================================

void waitForButtonRelease() {

  while (
    CircuitPlayground.leftButton() ||
    CircuitPlayground.rightButton()
  ) {

    delay(10);
  }

  // Debounce
  delay(50);
}

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 20, 4);

const int buttonP1 = 2;
const int buttonP2 = 13;
const int buttonMode = 7;

int timeOptions[] = {3, 5, 7, 10, 15};
int timeOptionIndex = 1; // default = 5 min
int START_TIME = timeOptions[timeOptionIndex] * 60;

int timeP1 = START_TIME;
int timeP2 = START_TIME;

bool isP1Turn = true;
bool gameStarted = false;

unsigned long lastUpdateTime = 0;
const unsigned long interval = 1000;

void setup() {
  pinMode(buttonP1, INPUT_PULLUP);
  pinMode(buttonP2, INPUT_PULLUP);
  pinMode(buttonMode, INPUT_PULLUP);

  lcd.begin();
  lcd.backlight();
  lcd.clear();

  showStartScreen();
}

void loop() {
  // Toggle time & reset
  if (digitalRead(buttonMode) == LOW) {
    timeOptionIndex = (timeOptionIndex + 1) % (sizeof(timeOptions) / sizeof(int));
    START_TIME = timeOptions[timeOptionIndex] * 60;
    resetClock();
    delay(300); // debounce
  }

  if (digitalRead(buttonP1) == LOW && isP1Turn && gameStarted) {
    isP1Turn = false;
    delay(200);
  }

  if (digitalRead(buttonP2) == LOW && !isP1Turn && gameStarted) {
    isP1Turn = true;
    delay(200);
  }

  if (gameStarted && millis() - lastUpdateTime >= interval) {
    lastUpdateTime = millis();

    if (isP1Turn && timeP1 > 0) timeP1--;
    else if (!isP1Turn && timeP2 > 0) timeP2--;

    updateDisplay();

    if (timeP1 == 0 || timeP2 == 0) {
      lcd.setCursor(0, 3);
      if (timeP1 == 0) lcd.print("Player 1 Time Out! ");
      else lcd.print("Player 2 Time Out! ");
      
      delay(2000);
      resetClock();
    }
  }

  // Auto start if either player presses
  if (!gameStarted && (digitalRead(buttonP1) == LOW || digitalRead(buttonP2) == LOW)) {
    gameStarted = true;
    delay(200);
  }
}

void updateDisplay() {
  lcd.setCursor(0, 0);
  lcd.print("Player 1: ");
  printTime(timeP1);
  lcd.print("  ");

  lcd.setCursor(0, 1);
  lcd.print("Player 2: ");
  printTime(timeP2);
  lcd.print("  ");

  lcd.setCursor(0, 2);
  lcd.print("Turn: P");
  lcd.print(isP1Turn ? "1           " : "2           ");
}

void printTime(int seconds) {
  int min = seconds / 60;
  int sec = seconds % 60;

  if (min < 10) lcd.print("0");
  lcd.print(min);
  lcd.print(":");
  if (sec < 10) lcd.print("0");
  lcd.print(sec);
}

void resetClock() {
  timeP1 = START_TIME;
  timeP2 = START_TIME;
  isP1Turn = true;
  gameStarted = false;

  lcd.clear();
  showStartScreen();
}

void showStartScreen() {
  lcd.setCursor(0, 0);
  lcd.print("Player 1: ");
  printTime(START_TIME);
  lcd.setCursor(0, 1);
  lcd.print("Player 2: ");
  printTime(START_TIME);

}

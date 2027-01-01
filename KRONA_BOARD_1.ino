
#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// ====================================
// KRONA V3 - BOARD 1
// DISPLAY AND EXPRESSION CONTROLLER
// ====================================

#define TFT_CS  D6
#define TFT_DC  D1
#define TFT_RST D2

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);

uint16_t eyeColor = ST77XX_CYAN;

bool eyesOpen = true;
bool happyExpression = false;
bool dashboardVisible = false;

unsigned long lastBlink = 0;
unsigned long lastStatus = 0;

String serialCommand = "";

void drawEyes() {
  tft.fillScreen(ST77XX_BLACK);

  if (eyesOpen) {
    tft.fillRoundRect(
      22, 43, 48, 39, 12, eyeColor
    );

    tft.fillRoundRect(
      90, 43, 48, 39, 12, eyeColor
    );

    if (happyExpression) {
      tft.fillRect(22, 43, 48, 12, ST77XX_BLACK);
      tft.fillRect(90, 43, 48, 12, ST77XX_BLACK);
    }
  } else {
    tft.fillRoundRect(
      22, 60, 48, 5, 3, eyeColor
    );

    tft.fillRoundRect(
      90, 60, 48, 5, 3, eyeColor
    );
  }
}

void showDashboard() {
  dashboardVisible = true;

  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_CYAN);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.println("KRONA");

  tft.setTextSize(1);
  tft.setCursor(10, 45);
  tft.println("1. EYES");

  tft.setCursor(10, 60);
  tft.println("2. GAMES");

  tft.setCursor(10, 75);
  tft.println("3. SETTINGS");

  tft.setCursor(10, 105);
  tft.println("SYSTEM READY");
}

void processCommand(String command) {
  command.trim();

  if (command == "EYES") {
    dashboardVisible = false;
    drawEyes();
  }
  else if (command == "DASHBOARD") {
    showDashboard();
  }
  else if (command == "HAPPY") {
    happyExpression = true;
    dashboardVisible = false;
    drawEyes();
  }
  else if (command == "NORMAL") {
    happyExpression = false;
    eyesOpen = true;
    dashboardVisible = false;
    drawEyes();
  }
  else if (command == "BLINK") {
    dashboardVisible = false;
    eyesOpen = false;
    drawEyes();
    delay(180);
    eyesOpen = true;
    drawEyes();
  }
  else if (command == "CYAN") {
    eyeColor = ST77XX_CYAN;
    drawEyes();
  }
  else if (command == "GREEN") {
    eyeColor = ST77XX_GREEN;
    drawEyes();
  }
  else if (command == "BLUE") {
    eyeColor = ST77XX_BLUE;
    drawEyes();
  }
  else if (command == "RED") {
    eyeColor = ST77XX_RED;
    drawEyes();
  }
  else if (command == "PING") {
    Serial.println("BOARD1_PONG");
  }
}

void setup() {
  Serial.begin(115200);

  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);

  tft.fillScreen(ST77XX_BLACK);

  tft.setTextColor(ST77XX_CYAN);
  tft.setTextSize(2);
  tft.setCursor(29, 28);
  tft.println("KRONA");

  delay(1000);

  drawEyes();

  lastBlink = millis();

  Serial.println("KRONA_BOARD_1_READY");
}

void loop() {
  unsigned long now = millis();

  if (!dashboardVisible && now - lastBlink >= 4000) {
    eyesOpen = false;
    drawEyes();

    delay(180);

    eyesOpen = true;
    drawEyes();

    lastBlink = millis();
  }

  while (Serial.available()) {
    char incoming = Serial.read();

    if (incoming == '\n') {
      processCommand(serialCommand);
      serialCommand = "";
    }
    else if (incoming != '\r' && serialCommand.length() < 40) {
      serialCommand += incoming;
    }
  }

  yield();
}

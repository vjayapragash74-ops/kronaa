
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// KRONA V3 - BOARD 1
// Display and eye animation controller

#define TFT_CS  D6
#define TFT_DC  D1
#define TFT_RST D2

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);

uint16_t eyeColor = ST77XX_CYAN;

bool eyesOpen = true;
bool happyExpression = false;

unsigned long lastBlink = 0;
unsigned long lastCommand = 0;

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

void startupAnimation() {
  tft.fillScreen(ST77XX_BLACK);

  tft.setTextColor(ST77XX_CYAN);
  tft.setTextSize(2);
  tft.setCursor(29, 28);
  tft.println("KRONA");

  tft.setTextSize(1);
  tft.setCursor(35, 55);
  tft.println("SYSTEM ONLINE");

  delay(1200);

  drawEyes();
}

void processCommand(String command) {
  command.trim();

  if (command == "HAPPY") {
    happyExpression = true;
    drawEyes();
  }
  else if (command == "NORMAL") {
    happyExpression = false;
    eyesOpen = true;
    drawEyes();
  }
  else if (command == "BLINK") {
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
}

void setup() {
  Serial.begin(115200);

  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);

  startupAnimation();
}

void loop() {
  unsigned long now = millis();

  if (now - lastBlink >= 4000) {
    eyesOpen = false;
    drawEyes();

    delay(180);

    eyesOpen = true;
    drawEyes();

    lastBlink = millis();
  }

  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    processCommand(command);
  }

  yield();
}

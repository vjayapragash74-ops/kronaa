
#include <Arduino.h>

// =====================================
// KRONA V3 - BOARD 2
// Touch interaction controller
// =====================================

#define TOUCH_1 D1
#define TOUCH_2 D2

const unsigned long DEBOUNCE_MS = 180;

bool previousTouch1 = false;
bool previousTouch2 = false;

unsigned long lastEventTime = 0;

void sendEvent(const char *eventName) {
  Serial.println(eventName);
}

void setup() {
  Serial.begin(115200);

  pinMode(TOUCH_1, INPUT);
  pinMode(TOUCH_2, INPUT);

  delay(300);

  Serial.println("KRONA_BOARD_2_READY");
}

void loop() {
  bool touch1 = digitalRead(TOUCH_1);
  bool touch2 = digitalRead(TOUCH_2);

  unsigned long now = millis();

  bool changed =
    touch1 != previousTouch1 ||
    touch2 != previousTouch2;

  if (changed && now - lastEventTime >= DEBOUNCE_MS) {

    if (touch1 && touch2) {
      sendEvent("BOTH");
    }
    else if (touch1) {
      sendEvent("TOUCH1");
    }
    else if (touch2) {
      sendEvent("TOUCH2");
    }
    else {
      sendEvent("RELEASE");
    }

    lastEventTime = now;
  }

  previousTouch1 = touch1;
  previousTouch2 = touch2;

  yield();
}

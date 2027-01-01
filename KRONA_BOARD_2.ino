
// KRONA V3 - BOARD 2
// Touch controller and sensor coordinator

#define TOUCH_1 D1
#define TOUCH_2 D2

bool previousTouch1 = false;
bool previousTouch2 = false;

unsigned long lastTouchTime = 0;

const unsigned long debounceTime = 180;

void setup() {
  Serial.begin(115200);

  pinMode(TOUCH_1, INPUT);
  pinMode(TOUCH_2, INPUT);

  Serial.println();
  Serial.println("KRONA BOARD 2 ONLINE");
}

void loop() {
  bool touch1 = digitalRead(TOUCH_1);
  bool touch2 = digitalRead(TOUCH_2);

  unsigned long now = millis();

  if (now - lastTouchTime >= debounceTime) {

    if (touch1 && touch2 &&
        (!previousTouch1 || !previousTouch2)) {

      Serial.println("BOTH");
      lastTouchTime = now;
    }
    else if (touch1 && !previousTouch1) {

      Serial.println("TOUCH1");
      lastTouchTime = now;
    }
    else if (touch2 && !previousTouch2) {

      Serial.println("TOUCH2");
      lastTouchTime = now;
    }
  }

  previousTouch1 = touch1;
  previousTouch2 = touch2;

  yield();
}

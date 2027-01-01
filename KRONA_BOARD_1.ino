
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// ---------- WIFI SETTINGS ----------
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ---------- KRONA SERVER ----------
const char* SERVER_URL =
  "https://krona-8bic.onrender.com/chat";

// Keep this token private.
// Enter the same token configured in Render.
const char* KRONA_TOKEN = "YOUR_PRIVATE_ACCESS_TOKEN";

// ---------- TFT DISPLAY ----------
#define TFT_CS  D6
#define TFT_DC  D1
#define TFT_RST D2

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);

String serialInput = "";
bool wifiConnected = false;

// ---------- JSON ESCAPING ----------
String jsonEscape(String value) {
  String output = "";

  for (unsigned int i = 0; i < value.length(); i++) {
    char c = value[i];

    if (c == '"' || c == '\\') {
      output += '\\';
      output += c;
    } else if (c == '\n') {
      output += "\\n";
    } else if (c == '\r') {
      output += "\\r";
    } else {
      output += c;
    }
  }

  return output;
}

// ---------- DISPLAY ----------
void showMessage(String title, String message) {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextWrap(true);

  tft.setTextColor(ST77XX_CYAN);
  tft.setTextSize(1);
  tft.setCursor(5, 8);
  tft.println(title);

  tft.drawFastHLine(5, 23, 150, ST77XX_CYAN);

  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(5, 32);
  tft.println(message);
}

// ---------- WIFI ----------
void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  showMessage("KRONA V3", "Connecting to WiFi...");

  Serial.println("Connecting to WiFi");

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 20000) {
    delay(500);
    Serial.print(".");
    yield();
  }

  wifiConnected = WiFi.status() == WL_CONNECTED;

  if (wifiConnected) {
    Serial.println();
    Serial.println("WIFI_CONNECTED");
    Serial.println(WiFi.localIP());

    showMessage("KRONA ONLINE", "WiFi connected.");
  } else {
    Serial.println();
    Serial.println("WIFI_FAILED");

    showMessage("KRONA", "WiFi connection failed.");
  }
}

// ---------- SEND QUESTION TO AI ----------
void askKrona(String question) {
  question.trim();

  if (question.length() == 0) {
    return;
  }

  if (WiFi.status() != WL_CONNECTED) {
    showMessage("KRONA", "WiFi disconnected.");
    Serial.println("ERROR: WIFI DISCONNECTED");
    return;
  }

  showMessage("KRONA THINKING", "Contacting Gemini AI...");
  Serial.println("Sending question...");

  BearSSL::WiFiClientSecure secureClient;

  // For initial testing only.
  // Production firmware should validate the server certificate.
  secureClient.setInsecure();

  HTTPClient https;

  if (!https.begin(secureClient, SERVER_URL)) {
    Serial.println("ERROR: SERVER CONNECTION FAILED");
    showMessage("KRONA ERROR", "Server connection failed.");
    return;
  }

  https.addHeader("Content-Type", "application/json");
  https.addHeader("x-krona-token", KRONA_TOKEN);

  String body = "{\"message\":\"" + jsonEscape(question) + "\"}";

  int httpCode = https.POST(body);

  if (httpCode > 0) {
    String response = https.getString();

    Serial.println("SERVER RESPONSE:");
    Serial.println(response);

    if (httpCode == 200) {
      int start = response.indexOf("\"reply\":\"");

      if (start >= 0) {
        start += 9;
        int finish = response.indexOf("\"", start);

        if (finish > start) {
          String reply = response.substring(start, finish);
          showMessage("KRONA REPLY", reply);
          Serial.println("KRONA: " + reply);
        } else {
          showMessage("KRONA", "AI replied. Check Serial Monitor.");
        }
      } else {
        showMessage("KRONA", "AI replied. Check Serial Monitor.");
      }
    } else {
      Serial.print("HTTP ERROR: ");
      Serial.println(httpCode);
      showMessage("KRONA ERROR", "Server error. Check Serial Monitor.");
    }
  } else {
    Serial.print("REQUEST ERROR: ");
    Serial.println(https.errorToString(httpCode));
    showMessage("KRONA ERROR", "Request failed.");
  }

  https.end();
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);
  delay(500);

  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);

  showMessage("KRONA V3", "Starting...");
  connectWiFi();

  Serial.println();
  Serial.println("KRONA_READY");
  Serial.println("Type ASK:your question");
}

// ---------- MAIN LOOP ----------
void loop() {
  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n' || c == '\r') {
      if (serialInput.startsWith("ASK:")) {
        String question = serialInput.substring(4);
        askKrona(question);
      }

      serialInput = "";
    } else if (serialInput.length() < 4000) {
      serialInput += c;
    }
  }

  if (WiFi.status() != WL_CONNECTED) {
    wifiConnected = false;
  }

  yield();
}


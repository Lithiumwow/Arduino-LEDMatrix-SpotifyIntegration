/*
  Spotify now playing on UNO R4 WiFi built-in 12x8 LED matrix (scrolling).

  Libraries (Library Manager):
    - ArduinoJson
    - ArduinoGraphics   (include order: ArduinoGraphics before Arduino_LED_Matrix)

  Board: Arduino UNO R4 WiFi
  Docs: https://docs.arduino.cc/tutorials/uno-r4-wifi/led-matrix/

  Edit NOW_PLAYING_USER_ID / ssid / pass below to your values.
*/

#include "WiFiS3.h"
#include "WiFiSSLClient.h"
#include <ArduinoJson.h>

#include "ArduinoGraphics.h"
#include "Arduino_LED_Matrix.h"

// ---------------------------------------------------------------------------
// Config
// ---------------------------------------------------------------------------

/** Same id as in https://nowplaying.aiden.tv/<THIS_ID> */
#ifndef NOW_PLAYING_USER_ID
#define NOW_PLAYING_USER_ID "621690590fa42b6e14340651"
#endif

static const char kJsonHost[] = "spotify.aidenwallis.co.uk";
static const unsigned long kPollIntervalMs = 10000;

// Put your WiFi details directly in this file before uploading.
static char ssid[] = "YOUR_WIFI_SSID";
static char pass[] = "YOUR_WIFI_PASSWORD";

ArduinoLEDMatrix matrix;

// Scroll text (padding helps readability on a tiny matrix)
static char scrollLine[200] = "   Spotify   ";

static unsigned long lastPollMs = 0;

// ---------------------------------------------------------------------------
// HTTP + JSON
// ---------------------------------------------------------------------------

static void buildJsonPath(char* out, size_t outLen) {
  snprintf(out, outLen, "/u/%s?json=true", NOW_PLAYING_USER_ID);
}

/**
 * HTTPS GET; reads full response then parses JSON body after \r\n\r\n.
 * Returns true if a usable status line was written to lineOut.
 */
static bool fetchNowPlaying(char* lineOut, size_t lineLen) {
  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }

  char path[64];
  buildJsonPath(path, sizeof(path));

  WiFiSSLClient client;
  if (!client.connect(kJsonHost, 443)) {
    Serial.println("SSL connect failed");
    return false;
  }

  client.print("GET ");
  client.print(path);
  client.println(" HTTP/1.1");
  client.print("Host: ");
  client.println(kJsonHost);
  client.println("User-Agent: UNO-R4-WiFi-Spotify");
  client.println("Connection: close");
  client.println();

  char resp[2048];
  size_t n = 0;
  unsigned long t0 = millis();
  while (n < sizeof(resp) - 1 && millis() - t0 < 20000UL) {
    while (client.available() && n < sizeof(resp) - 1) {
      resp[n++] = (char)client.read();
    }
    if (!client.connected() && !client.available()) {
      break;
    }
    delay(1);
  }
  resp[n] = '\0';
  client.stop();

  char* body = strstr(resp, "\r\n\r\n");
  if (!body) {
    Serial.println("No HTTP body in response");
    return false;
  }
  body += 4;

  StaticJsonDocument<512> doc;
  DeserializationError err = deserializeJson(doc, body);
  if (err) {
    Serial.print("JSON parse error: ");
    Serial.println(err.c_str());
    return false;
  }

  if (doc.containsKey("error")) {
    strncpy(lineOut, "Nothing playing", lineLen - 1);
    lineOut[lineLen - 1] = '\0';
    return true;
  }

  const char* sn = doc["songName"].as<const char*>();
  if (!sn || sn[0] == '\0') {
    strncpy(lineOut, "Nothing playing", lineLen - 1);
  } else {
    strncpy(lineOut, sn, lineLen - 1);
  }
  lineOut[lineLen - 1] = '\0';
  return true;
}

// ---------------------------------------------------------------------------
// Matrix (official TextWithArduinoGraphics pattern)
// ---------------------------------------------------------------------------

static void drawScrollingLine() {
  matrix.beginDraw();
  matrix.stroke(0xFFFFFFFF);
  matrix.textScrollSpeed(50);
  matrix.textFont(Font_5x7);
  matrix.beginText(0, 1, 0xFFFFFF);
  matrix.println(scrollLine);
  matrix.endText(SCROLL_LEFT);
  matrix.endDraw();
}

static void printWifiStatus() {
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  Serial.println("Spotify LED matrix (UNO R4 WiFi)");

  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("WiFi module not found");
    while (true) {
      delay(1000);
    }
  }

  String fv = WiFi.firmwareVersion();
  if (fv < WIFI_FIRMWARE_LATEST_VERSION) {
    Serial.println("Consider updating WiFi firmware (Tools / Firmware Updater)");
  }

  strncpy(scrollLine, "   WiFi...   ", sizeof(scrollLine) - 1);
  scrollLine[sizeof(scrollLine) - 1] = '\0';

  matrix.begin();

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print("Connecting to ");
    Serial.println(ssid);
    WiFi.begin(ssid, pass);
    delay(8000);
  }
  printWifiStatus();

  strncpy(scrollLine, "   Fetching...   ", sizeof(scrollLine) - 1);
  scrollLine[sizeof(scrollLine) - 1] = '\0';

  char fetched[sizeof(scrollLine)];
  if (fetchNowPlaying(fetched, sizeof(fetched))) {
    snprintf(scrollLine, sizeof(scrollLine), "   %s   ", fetched);
  } else {
    strncpy(scrollLine, "   Fetch failed   ", sizeof(scrollLine) - 1);
    scrollLine[sizeof(scrollLine) - 1] = '\0';
  }
  lastPollMs = millis();
}

void loop() {
  unsigned long now = millis();
  if (now - lastPollMs >= kPollIntervalMs) {
    lastPollMs = now;
    if (WiFi.status() == WL_CONNECTED) {
      char fetched[sizeof(scrollLine)];
      if (fetchNowPlaying(fetched, sizeof(fetched))) {
        snprintf(scrollLine, sizeof(scrollLine), "   %s   ", fetched);
        Serial.print("Now: ");
        Serial.println(fetched);
      } else {
        Serial.println("Poll failed (keeping previous text)");
      }
    } else {
      Serial.println("WiFi lost - reconnecting");
      WiFi.disconnect();
      delay(500);
      WiFi.begin(ssid, pass);
    }
  }

  drawScrollingLine();
}

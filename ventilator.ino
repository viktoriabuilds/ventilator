#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid     = "";
const char* password = "";

const int ledPin = 5;   // D1 = GPIO5 on NodeMCU
bool ledState = false;

ESP8266WebServer server(80);

// ── handlers ──────────────────────────────────────────────
void handleRoot() {
  server.send(200, "text/plain", ledState ? "ON" : "OFF");
}

void handleOn() {
  ledState = true;
  digitalWrite(ledPin, HIGH);
  server.send(200, "text/plain", "ON");
}

void handleOff() {
  ledState = false;
  digitalWrite(ledPin, LOW);
  server.send(200, "text/plain", "OFF");
}

void handleToggle() {
  ledState = !ledState;
  digitalWrite(ledPin, ledState ? HIGH : LOW);
  server.send(200, "text/plain", ledState ? "ON" : "OFF");
}

void handleStatus() {
  String json = "{\"led\":\"" + String(ledState ? "ON" : "OFF") + "\"}";
  server.send(200, "application/json", json);
}

// ── setup ─────────────────────────────────────────────────
void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  Serial.begin(115200);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // Register endpoints
  server.on("/",        handleRoot);
  server.on("/on",      handleOn);
  server.on("/off",     handleOff);
  server.on("/toggle",  handleToggle);
  server.on("/status",  handleStatus);

  server.begin();
  Serial.println("HTTP server started");
}

// ── loop ──────────────────────────────────────────────────
void loop() {
  server.handleClient();
}

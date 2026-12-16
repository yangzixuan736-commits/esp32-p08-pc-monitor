#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "Board.h"
#include "Dashboard.h"
#include "Settings.h"

WebServer server(80);
int cpu = 0, ram = 0;
uint32_t lastSample = 0;
bool haveData = false, showRam = false, warned = false;

void receiveSample() {
  static char line[32];
  static size_t used = 0;
  static bool drop = false;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r') continue;
    if (c != '\n') {
      if (used < sizeof(line) - 1) line[used++] = c;
      else drop = true;
      continue;
    }
    line[used] = 0;
    int cval, rval;
    char extra;
    if (!drop && sscanf(line, "PC,%3d,%3d%c", &cval, &rval, &extra) == 2 &&
        cval >= 0 && cval <= 100 && rval >= 0 && rval <= 100) {
      lastSample = millis();
      haveData = true;
      cpu = cval;
      ram = rval;
      if (cpu >= WARN_AT && !warned) {
        board::beep(1400, 160);
        warned = true;
      }
      if (cpu < WARN_AT - 5) warned = false;
      board::color(cpu * 65 / 100, (100 - cpu) * 65 / 100, 2);
    }
    used = 0;
    drop = false;
  }
}

void setup() {
  Serial.begin(115200);
  board::beginKeys();
  board::beginDisplay();
  board::beginPixels();
  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP(AP_NAME, AP_PASSWORD)) Serial.println("AP start failed");
  server.on("/", []() { server.send_P(200, "text/html; charset=utf-8", dashboard); });
  server.on("/data", []() {
    char json[100];
    snprintf(json, sizeof(json), "{\"online\":%s,\"cpu\":%d,\"ram\":%d}",
             haveData ? "true" : "false", cpu, ram);
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", json);
  });
  server.begin();
}

void loop() {
  receiveSample();
  if (haveData && millis() - lastSample > 4500) {
    haveData = false;
    warned = false;
    board::color(0,0,8);
    board::dashes();
  }
  if (board::pressed(0)) {
    showRam = !showRam;
    board::beep(showRam ? 1600 : 800,60);
  }
  if (haveData) board::showNumber(showRam ? ram : cpu);
  server.handleClient();
  delay(2);
}

// #include <WiFi.h>
// #include <FirebaseESP32.h>
// #include <HTTPClient.h>
// #include <TimeLib.h>
// #include <ArduinoJson.h>
// #include "log.hpp"
// #include "config.h"
// #include "Webserver.hpp"
// #include "utils.hpp"
// #include "process.hpp"


// WebServerHandler webServer;
// void setup() {
//   Serial.begin(115200);
//   pinMode(ledPin, OUTPUT);
//   pinMode(ledV, OUTPUT);
//   pinMode(Pause, INPUT_PULLUP);
//   pinMode(Relay1, OUTPUT);
//   pinMode(Relay2, OUTPUT);
//   pinMode(Relay3, OUTPUT);
//   pinMode(Relay4, OUTPUT);
//   digitalWrite(Relay1, true);
//   digitalWrite(Relay2, true);
//   digitalWrite(Relay3, true);
//   digitalWrite(Relay4, true);
//   digitalWrite(ledPin, LOW);
//   digitalWrite(ledV, LOW);
//   wifiBegin();
//   webServer.begin();
//   initTimer();
//   firebaseConnection();
// }

// void loop() {
//   if (WiFi.status() == WL_CONNECTED) {
//     if (flagtostart) {
//       Firebase.getBool(fbdo, "/estado");
//       bool estado = fbdo.to<bool>();

//       if (modo == 0) {
//         modo0();
//       }
//       if (modo == 1) {
//         modo1();
//       }
//     }
//   } else {
//     wifiBegin();  //ESP.restart();
//   }
//   webServer.handleClient();
// }

#include <WiFi.h>
#include <FirebaseESP32.h>
#include <HTTPClient.h>
#include <TimeLib.h>
#include <ArduinoJson.h>
#include "config.h"
#include "log.hpp"
#include "Webserver.hpp"
#include "utils.hpp"
#include "process.hpp"

WebServerHandler webServer;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  pinMode(ledV, OUTPUT);
  pinMode(Pause, INPUT_PULLUP);
  pinMode(Relay1, OUTPUT);
  pinMode(Relay2, OUTPUT);
  pinMode(Relay3, OUTPUT);
  pinMode(Relay4, OUTPUT);
  digitalWrite(Relay1, true);
  digitalWrite(Relay2, true);
  digitalWrite(Relay3, true);
  digitalWrite(Relay4, true);
  digitalWrite(ledPin, LOW);
  digitalWrite(ledV, LOW);
  wifiBegin();
  webServer.begin();
  initTimer();
  firebaseConnection();
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    if (flagtostart) {
      Firebase.getBool(fbdo, "/estado");
      bool estado = fbdo.to<bool>();

      if (modo == 0) {
        modo0();
      }
    }
  } else {
    wifiBegin();  //ESP.restart();
  }
  webServer.handleClient();
}
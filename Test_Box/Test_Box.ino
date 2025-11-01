#include <WiFi.h>
#include <FirebaseESP32.h>
#include <HTTPClient.h>
#include <TimeLib.h>
#include <ArduinoJson.h>
#include "config.h"
#include "log.hpp"
#include "Webserver.hpp"
#include "Eventos.hpp"
#include "utils.hpp"
#include "ProcessInterface.hpp"
#include "ModoBarreraSimple.hpp"
#include "ModoBarreraLazo.hpp"

WebServerHandler webServer;
ProcessInterface* modoActual = nullptr;
ModoBarreraSimple modoSimple;
ModoBarreraLazo modoLazo;
Eventos eventos;

// Variables globales existentes
extern int tiempoAbrir;
extern int tiempoCerrar;
extern int counter;
extern volatile bool flagtostart;
extern bool pausaActiva;
extern int etapa;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  pinMode(ledV, OUTPUT);
  pinMode(WifiConn, OUTPUT);
  pinMode(Pause, INPUT_PULLUP);
  pinMode(Relay1, OUTPUT);
  pinMode(Relay2, OUTPUT);
  pinMode(Relay3, OUTPUT);
  pinMode(Relay4, OUTPUT);
  digitalWrite(Relay1, HIGH);
  digitalWrite(Relay2, HIGH);
  digitalWrite(Relay3, HIGH);
  digitalWrite(Relay4, HIGH);
  digitalWrite(ledPin, LOW);
  digitalWrite(ledV, LOW);
  digitalWrite(WifiConn, LOW);

  // Inicializar con modo simple por defecto
  modo = 0;
  modoActual = &modoSimple;

  // Configurar tiempos iniciales
  // modoActual->setTiempoAbrir(tiempoAbrir);
  // modoActual->setTiempoCerrar(tiempoCerrar);
  // Configurar tiempos iniciales para AMBOS modos
  modoSimple.setTiempoAbrir(tiempoAbrir);
  modoSimple.setTiempoCerrar(tiempoCerrar);

  modoLazo.setTiempoAbrir(tiempoAbrir);
  modoLazo.setTiempoCerrar(tiempoCerrar);

  // También configurar el modo actual (redundante pero seguro)
  modoActual->setTiempoAbrir(tiempoAbrir);
  modoActual->setTiempoCerrar(tiempoCerrar);
  WiFi.onEvent([](WiFiEvent_t event, WiFiEventInfo_t info) {
  switch (event) {
    case WIFI_EVENT_STA_DISCONNECTED:
      Serial.println("Wi-Fi desconectado. Intentando reconectar...");
      digitalWrite(WifiConn, LOW);
      wifiConnecting = false;  // Permite reintento
      break;

    case IP_EVENT_STA_GOT_IP:
      Serial.print("Wi-Fi reconectado. IP: ");
      Serial.println(WiFi.localIP());
      digitalWrite(WifiConn, HIGH);
      break;
  }
});


  wifiBegin();
  webServer.begin();
  initTimer();
  firebaseConnection();
}

// void loop() {
//     webServer.handleClient();

//   if (WiFi.status() == WL_CONNECTED) {
//     if (flagtostart) {
//       // Validar estado en Firebase (si lo usas)
//       Firebase.getBool(fbdo, "/estado");
//       bool estado = fbdo.to<bool>();

//       // Ejecutar siempre el modo actual (simple o lazo)
//       if (modoActual != nullptr) {
//         modoActual->execute();
//       }
//     }
//   } else {
//     wifiBegin();
//   }
// }

void loop() {
  webServer.handleClient();

  // Verificar conexión Wi-Fi
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastWifiAttempt > wifiRetryInterval) {
      lastWifiAttempt = millis();
      Serial.println("Intentando reconexión Wi-Fi...");
      wifiBegin();
    }
  } else {
    // Solo ejecutar el modo si hay conexión activa
    if (flagtostart && modoActual != nullptr) {
      Firebase.getBool(fbdo, "/estado");
      bool estado = fbdo.to<bool>();
      modoActual->execute();
    }
  }
}

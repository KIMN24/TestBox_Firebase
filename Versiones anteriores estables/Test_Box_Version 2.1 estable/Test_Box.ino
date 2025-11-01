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
  
  wifiBegin();
  webServer.begin();
  initTimer();
  firebaseConnection();
}

void loop() {
    webServer.handleClient();

  if (WiFi.status() == WL_CONNECTED) {
    if (flagtostart) {
      // Validar estado en Firebase (si lo usas)
      Firebase.getBool(fbdo, "/estado");
      bool estado = fbdo.to<bool>();

      // Ejecutar siempre el modo actual (simple o lazo)
      if (modoActual != nullptr) {
        modoActual->execute();
      }
    }
  } else {
    wifiBegin();
  }
}

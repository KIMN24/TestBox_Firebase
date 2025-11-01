// ========================== FUNCIONES PARA LOS PROCESOS ============================
#ifndef UTILS_HPP
#define UTILS_HPP

#include "log.hpp"

// Obtiene la fecha y hora actual desde la API de TimeZoneDB
String getDateTimeString() {
  HTTPClient http;
  http.begin("http://api.timezonedb.com/v2.1/get-time-zone?key=9W5GP4UHSQYY&format=json&by=zone&zone=America/Mexico_City");
  int httpCode = http.GET();

  if (httpCode == 200) {
    String payload = http.getString();
    DynamicJsonDocument doc(1024);
    deserializeJson(doc, payload);
    String dateTime = doc["formatted"];

    // Formato deseado: dd/mm/yyyy hh:mm:ss
    int year = dateTime.substring(0, 4).toInt();
    int month = dateTime.substring(5, 7).toInt();
    int day = dateTime.substring(8, 10).toInt();
    int hour = dateTime.substring(11, 13).toInt();
    int minute = dateTime.substring(14, 16).toInt();
    int second = dateTime.substring(17, 19).toInt();

    char buffer[20];
    snprintf(buffer, sizeof(buffer), "%02d/%02d/%04d %02d:%02d:%02d",
             day, month, year, hour, minute, second);
    return String(buffer);
  }

  http.end();
  return "Fecha no disponible";
}

// Activa los cuatro relés.
void RelaysOp() {
  digitalWrite(Relay1, true);
  digitalWrite(Relay2, true);
  digitalWrite(Relay3, true);
  digitalWrite(Relay4, true);
  //etapa = 1;
}

// Desactiva los cuatro relés.
void RelaysCl() {
  digitalWrite(Relay1, false);
  digitalWrite(Relay2, false);
  digitalWrite(Relay3, false);
  digitalWrite(Relay4, false);
  //etapa = 2;
}

// Verifica si el botón de pausa fue presionado y actualiza el estado del sistema
void actualizarEstadoPausa() {
  bool estadoActual = digitalRead(Pause);
  if (estadoActual == LOW && ultimoEstadoPausa == true) {
    pausaActiva = !pausaActiva;  // Cambia de estado al presionar el botón
    String timestamp = getDateTimeString();
    if (pausaActiva) {
      digitalWrite(ledV, HIGH);
      digitalWrite(ledPin, LOW);
      addLogEvent("[Pausado] " + getDateTimeString());
      Serial.println("Proceso pausado.");
    } else {
      digitalWrite(ledV, LOW);
      digitalWrite(ledPin, HIGH);
      addLogEvent("[Reanudado] " + getDateTimeString());
      Serial.println("Proceso reanudado.");
    }
    delay(200);  // Antirebote 
  }
  ultimoEstadoPausa = estadoActual;
}

// Espera `limite` segundos con control de pausa y cambia a `sigEtapa` al finalizar
void esperar(int limite, int sigEtapa) {
  int segundosTranscurridos = 0;

  while (segundosTranscurridos <= limite) {
    actualizarEstadoPausa();  // Verifica si se presionó el botón de pausa

    if (pausaActiva) {
      Serial.println("Pausa detectada durante espera.");
      // Espera aquí hasta que se quite la pausa
      while (pausaActiva) {
        actualizarEstadoPausa();  // Sigue escuchando el botón para reanudar
        delay(100);
      }
      Serial.println("Reanudando espera...");
    }

    if (interruptCounter > 0) {
      Serial.print("SEGUNDO: ");
      Serial.println(segundosTranscurridos);
      portENTER_CRITICAL(&timerMux);
      interruptCounter = 0;
      portEXIT_CRITICAL(&timerMux);
      segundosTranscurridos++;
    }

    delay(5);  // Evita saturar la CPU
  }

  etapa = sigEtapa;
}


// Obtiene hora y fecha actuales desde la API y almacena en arreglos globales
void getHour() {
  //Peticion http
  HTTPClient http;
  http.begin(timezonedb);
  int httpResponseCode = http.GET();
  String payload = "...";
  if (httpResponseCode > 0) {
    payload = http.getString();
  } else {
    Serial.print("error code: ");
    Serial.println(httpResponseCode);
  }
  http.end();

  //Extraccion de JSON
  StaticJsonDocument<512> doc;
  DeserializationError error = deserializeJson(doc, payload);
  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }
  timestamp = doc["timestamp"];  // "2022-08-23 10:23:15"

  fechaArr[0] = day(timestamp);
  fechaArr[1] = month(timestamp);
  fechaArr[2] = year(timestamp);
  horaArr[0] = hour(timestamp);
  horaArr[1] = minute(timestamp);
  horaArr[2] = second(timestamp);
}

// Incrementa contador y sube datos a Firebase; verifica si cambia el modo por hora
void subiryVerificarInfo() {
  counter++;
  getHour();
  Firebase.setInt(fbdo, path, counter);

  fecha = String(fechaArr[0]) + "/" + String(fechaArr[1]) + "/" + String(fechaArr[2]);
  hora = String(horaArr[0]) + ":" + String(horaArr[1]) + ":" + String(horaArr[2]);
  String datos = fecha + " | " + hora + " | " + String(counter);
  Firebase.pushString(fbdo, "/moves", datos);

  if (counter % 100 == 0) {
    fecha = String(fechaArr[0]) + "/" + String(fechaArr[1]) + "/" + String(fechaArr[2]);
    hora = String(horaArr[0]) + ":" + String(horaArr[1]) + ":" + String(horaArr[2]);
    String datos2 = fecha + " | " + hora + " | " + String(counter);
    Firebase.pushString(fbdo, "/counterAndDateLeds", datos2);
  }

  if (horaArr[0] >= 23 || horaArr[0] < 8) {
    epochs = 0;
    modo = 1;
  }

  etapa = 0;
}


// ========================== CONEXIÓN FIREBASE ============================
void firebaseConnection() {
  //FireBase connection
  config.host = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
  Firebase.getInt(fbdo, path);
  counter = fbdo.to<int>();
  Serial.print("El contador estaba en: ");
  Serial.println(counter);
}

// ========================== CONEXIÓN WIFI ===============================

void wifiBegin() {
  digitalWrite(ledPin, HIGH);
  WiFi.mode(WIFI_STA);

  // Define IP estática
  IPAddress local_ip(192, 168, 200, 87);  // IP deseada para el ESP32
  IPAddress gateway(192, 168, 200, 254);  // Dirección del router
  IPAddress subnet(255, 255, 255, 0);     // Máscara de subred
  IPAddress dns(8, 8, 8, 8);              // Servidor DNS (opcional)

  // Configura IP estática
  if (!WiFi.config(local_ip, gateway, subnet, dns)) {
    Serial.println("Error al configurar IP estática");
  }

  WiFi.begin(ssid.c_str(), password.c_str());

  int attempts = 0;
  Serial.print(F("Conectando al wifi "));
  Serial.print(ssid);
  while (WiFi.status() != WL_CONNECTED && attempts < 10) {
    Serial.print(F("."));
    attempts++;
    delay(500);
  }

  if (WiFi.status() == WL_CONNECTED) {
    getHour();
    String timestamp = getDateTimeString();
    if (!wifiConnectedPreviously) {
      addLogEvent("[Conectado] " + timestamp);
      wifiConnectedPreviously = true;
    } else {
      addLogEvent("[Reconectado] " + timestamp);
    }

    Serial.println("\nConectado.");
    Serial.print("IP asignada: ");
    Serial.println(WiFi.localIP());
    digitalWrite(ledPin, LOW);

  } else {
    addLogEvent("[Desconectado] " + getDateTimeString());
    Serial.println("\nNo se pudo conectar.");
    digitalWrite(ledPin, HIGH);
    wifiConnectedPreviously = false;
  }
}

#endif
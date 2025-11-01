#ifndef WEB_HPP
#define WEB_HPP
// =================================== WEB SERVER  ============================================
#include <WebServer.h>
//#include "utils.hpp"

extern int tiempoAbrir;
extern int tiempoCerrar;
extern int counter;
extern volatile bool flagtostart;
const char* www_username = "admin";
const char* www_password = "1234";


class WebServerHandler {
public:

  WebServerHandler() {}

  void begin() {
    Serial.begin(115200);
    server.on("/", HTTP_GET, std::bind(&WebServerHandler::handleRoot, this));
    server.on("/start", HTTP_GET, [this]() {
    flagtostart = true;
    //String timestamp = getDateTimeString();
    server.send(200, "text/plain", "Sistema iniciado manualmente");
   addLogEvent("[START] ");});
    server.on("/setTimes", HTTP_POST, std::bind(&WebServerHandler::handleSetTimes, this));
    server.on("/get-counter", HTTP_GET, [this]() {server.send(200, "text/plain", String(counter));});
    server.on("/reset-counter", HTTP_POST, [this]() {
  if (!server.authenticate(www_username, www_password)) {
    return server.requestAuthentication();
  }

  // Elimina en Firebase
  if (Firebase.deleteNode(fbdo, path)) {
    Serial.println("Contador eliminado de Firebase");
  } else {
    Serial.print("Error eliminando en Firebase: ");
    Serial.println(fbdo.errorReason());
  }
  counter = 0;
  server.send(200, "text/plain", "Conteo reiniciado");
});

    server.on("/event-log", HTTP_GET, [this]() {
  String response;
  for (const auto& entry : eventLog) {
    response += entry + "\n";
  }
  server.send(200, "text/plain", response);
});
    server.begin();
  }

  void handleClient() {
    server.handleClient();  //Maneja las solicitudes entrantes del cliente HTTP.
  }

private:
  WebServer server;
  void handleRoot() {
  String html = "<html><head>\
      <style>\
         body{\
         background-color:#141f42;\
         color:white;\
         font-family:Poppins, sans-serif;\
         }\
         .boton-update {\
         background-color: #5A6063;\
         color: white;\
         padding: 10px 10px;\
         border: none;\
         border-radius: 3px;\
         cursor: pointer;\
         font-size: 11px;\
         font-family: 'Poppins', sans-serif;\
         width: 80px;\
         margin-top: 10px;\
         margin-left: 216px;\
         }\
         .boton-update:hover {\
         background-color: #2F3234;\
         }\
         .boton-start {\
         background-color: #5A6063;\
         color: white;\
         padding: 10px 10px;\
         border: none;\
         border-radius: 3px;\
         cursor: pointer;\
         font-size: 11px;\
         font-family: 'Poppins', sans-serif;\
         width: 80px;\
         margin-top: 15px;\
         margin-left: 110px;\
         }\
         .boton-start:hover {\
         background-color: #2F3234;\
         }\
         .input-open {\
         margin-left: 20px;\
         width: 150px;\
         }\
         .input-close {\
         margin-left: 20px;\
         width: 150px;\
         }\
      </style>\
   </head><body>\
      <h1 style=\"text-align: center; margin-top: 10px;\">Barrier Simulation</h1>\
      <h2 style=\"text-align: left;\">Press play to init the test</h2>\
      <button class= \"boton-start\" onclick=\"fetch('/start')\">Play</button>\
      <h2>Time settings</h2>\
      <form action='/setTimes' method='POST'>\
         <label>Time to open (s):</label>\
         <input type='number' name='abrir' class='input-open' value='" + String(tiempoAbrir) + "'><br><br>\
         <label>Time to close (s):</label>\
         <input type='number' name='cerrar' class='input-close' value='" + String(tiempoCerrar) + "'><br><br>\
         <input type='submit' value='Actualizar' class='boton-update'>\
      </form>\
      <h2>Counts</h2>\
      <div style=\"border: 1px solid #ccc; padding: 10px; margin-bottom: 20px;\">\
      <span style=\"font-size: 32px;\" id=\"contador\">0</span>\
      </div>\
      <form method=\"POST\" action=\"/reset-counter\" onsubmit=\"return confirm('¿Seguro que deseas borrar el conteo?');\">\
      <input type=\"submit\" value=\"Reiniciar Conteo\" />\
      </form>\
      <h2>Logs</h2>\
      <div style=\"border: 1px solid #ccc; padding: 10px; margin-bottom: 20px;\"width: 200px; height: 60px;\">\
      <pre id=\"logContent\" style=\"margin: 0;\" \"font-size: 32px;\"</pre>\
      </div>\
      <script>\
         function actualizarConteo() {\
             fetch('/get-counter')\
                 .then(response => response.text())\
                 .then(data => {\
                     document.getElementById('contador').innerText = data;\
                 });\
         }\
         function actualizarLogs() {\
             fetch('/event-log')\
                 .then(response => response.text())\
                 .then(data => {\
                     document.getElementById('logContent').innerText = data;\
                 });\
         }\
         setInterval(actualizarConteo, 1000);\
         setInterval(actualizarLogs, 3000);\
         actualizarConteo();\
          actualizarLogs();\
      </script>\
   </body></html>";
  server.send(200, "text/html", html);
}

  void handleSetTimes() {
  if (server.hasArg("abrir") && server.hasArg("cerrar")) {
    tiempoAbrir = server.arg("abrir").toInt();
    tiempoCerrar = server.arg("cerrar").toInt();
    Serial.println("Tiempos actualizados:");
    Serial.println("Abrir: " + String(tiempoAbrir));
    Serial.println("Cerrar: " + String(tiempoCerrar));
  }
  server.sendHeader("Location", "/");
  server.send(303); // Redirecciona al inicio
}
};
#endif
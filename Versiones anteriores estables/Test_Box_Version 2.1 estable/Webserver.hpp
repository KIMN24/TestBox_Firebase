// #pragma once
// #include <WebServer.h>
// #include "ProcessInterface.hpp"
// #include "ModoBarreraSimple.hpp"
// #include "ModoBarreraLazo.hpp"
// #include "Eventos.hpp"

// // Variables globales
// extern int tiempoAbrir;
// extern int tiempoCerrar;
// extern Eventos eventos;
// extern int counter;
// extern volatile bool flagtostart;
// extern int modo;  // 0 = Simple, 1 = Lazo, 2 = Eventos
// extern ProcessInterface* modoActual;
// extern ModoBarreraSimple modoSimple;
// extern ModoBarreraLazo modoLazo;

// const char* www_username = "admin";
// const char* www_password = "1234";

// class WebServerHandler {
// public:
//   WebServerHandler() {}

//   void begin() {

//     server.on("/", HTTP_GET, std::bind(&WebServerHandler::handleRoot, this));
//     server.on("/start", HTTP_GET, [this]() {
//       flagtostart = true;
//       server.send(200, "text/plain", "Sistema iniciado manualmente");
//       addLogEvent("[START] ");
//     });

//     server.on("/setTimes", HTTP_POST, std::bind(&WebServerHandler::handleSetTimes, this));

//     server.on("/get-counter", HTTP_GET, [this]() {
//       server.send(200, "text/plain", String(counter));
//     });

//     server.on("/reset-counter", HTTP_POST, [this]() {
//       if (!server.authenticate(www_username, www_password)) {
//         return server.requestAuthentication();
//       }

//       if (Firebase.deleteNode(fbdo, path)) {
//         Serial.println("Contador eliminado de Firebase");
//       } else {
//         Serial.print("Error eliminando en Firebase: ");
//         Serial.println(fbdo.errorReason());
//       }
//       counter = 0;
//       server.send(200, "text/plain", "Conteo reiniciado");
//     });

//     server.on("/event-log", HTTP_GET, [this]() {
//       String response;
//       for (const auto& entry : eventLog) {
//         response += entry + "\n";
//       }
//       server.send(200, "text/plain", response);
//     });

//     // Endpoint para cambiar el modo
//     server.on("/set-mode", HTTP_POST, [this]() {
//       if (server.hasArg("modo")) {
//         int nuevoModo = server.arg("modo").toInt();
//         if (nuevoModo == 0) {
//           modoActual = &modoSimple;
//         } else if (nuevoModo == 1) {
//           modoActual = &modoLazo;
//         } else if (nuevoModo == 2) {
//           modoActual = &eventos;
//         }
//         modo = nuevoModo;

//         Serial.print("Modo cambiado a: ");
//         switch (nuevoModo) {
//           case 0: Serial.println("Barrera Simple"); break;
//           case 1: Serial.println("Barrera con Lazo"); break;
//           case 2: Serial.println("Eventos"); break;
//           default: Serial.println("Desconocido"); break;
//         }
//       }
//       // server.sendHeader("Location", "/");
//       // server.send(303);
//         handleRoot();
//     });

//     // NUEVO: Endpoint para cambiar el evento dentro de "Eventos"
//     server.on("/set-evento", HTTP_POST, [this]() {
//       if (server.hasArg("evento")) {
//         int nuevoEvento = server.arg("evento").toInt();
//         eventos.setEvento(nuevoEvento);
//         Serial.print("Evento cambiado a: ");
//         switch (nuevoEvento) {
//           case 0: Serial.println("L0"); break;
//           case 1: Serial.println("L1"); break;
//           case 2: Serial.println("L2"); break;
//           default: Serial.println("Desconocido"); break;
//         }
//       }
//       // server.sendHeader("Location", "/");
//       // server.send(303);
//         handleRoot();
//     });

//     server.begin();
//   }

//   void handleClient() {
//     server.handleClient();
//   }

// private:
//   WebServer server;

//   void handleRoot() {
//     String html = "<html><head>\
//       <style>\
//          body{background-color:#141f42;color:white;font-family:Poppins,sans-serif;}\
//          .boton-update{background-color:#5A6063;color:white;padding:10px 10px;border:none;border-radius:3px;cursor:pointer;font-size:11px;width:80px;margin-top:10px;margin-left:216px;}\
//          .boton-update:hover{background-color:#2F3234;}\
//          .boton-start{background-color:#5A6063;color:white;padding:10px 10px;border:none;border-radius:3px;cursor:pointer;font-size:11px;width:80px;margin-top:15px;margin-left:110px;}\
//          .boton-start:hover{background-color:#2F3234;}\
//          .input-open,.input-close{margin-left:20px;width:150px;}\
//       </style>\
//    </head><body>\
//       <h1 style=\"text-align: center; margin-top: 10px;\">Barrier Simulation</h1>\
//       <h2>Modo de Operación</h2>\
// <form action='/set-mode' method='POST'>\
//   <label>Selecciona el modo:</label>\
//   <select name='modo'>\
//     <option value='0'"
//                   + String((modo == 0) ? " selected" : "") + ">Barrera Simple</option>\
//     <option value='1'"
//                   + String((modo == 1) ? " selected" : "") + ">Barrera con Lazo</option>\
//     <option value='2'"
//                   + String((modo == 2) ? " selected" : "") + ">Eventos (L0-L2)</option>\
//   </select>\
//   <input type='submit' value='Cambiar' class='boton-update'>\
// </form>";

//     // Mostrar selección de eventos solo si el modo es Eventos
//     if (modo == 2) {
//       html += "<h2>Selecciona Evento</h2>\
//   <form action='/set-evento' method='POST'>\
//     <label>Evento:</label>\
//     <select name='evento'>\
//       <option value='0'"
//               + String((eventos.getEvento() == 0) ? " selected" : "") + ">L0</option>\
//       <option value='1'"
//               + String((eventos.getEvento() == 1) ? " selected" : "") + ">L1</option>\
//       <option value='2'"
//               + String((eventos.getEvento() == 2) ? " selected" : "") + ">L2</option>\
//     </select>\
//     <input type='submit' value='Cambiar Evento' class='boton-update'>\
//   </form>";
//     }

//     html += "<h2 style='text-align: left;'>Press play to init the test</h2>\
// <button class='boton-start' onclick=\"fetch('/start')\">Play</button>\
//       <h2>Time settings</h2>\
//       <form action='/setTimes' method='POST'>\
//          <label>Time to open (s):</label>\
//          <input type='number' name='abrir' class='input-open' value='"
//             + String(tiempoAbrir) + "'><br><br>\
//          <label>Time to close (s):</label>\
//          <input type='number' name='cerrar' class='input-close' value='"
//             + String(tiempoCerrar) + "'><br><br>\
//          <input type='submit' value='Actualizar' class='boton-update'>\
//       </form>\
//       <h2>Counts</h2>\
//       <div style=\"border: 1px solid #ccc; padding: 10px; margin-bottom: 20px;\">\
//       <span style=\"font-size: 32px;\" id=\"contador\">0</span>\
//       </div>\
//       <form method='POST' action='/reset-counter' onsubmit=\"return confirm('¿Seguro que deseas borrar el conteo?');\">\
//       <input type='submit' value='Reiniciar Conteo' />\
//       </form>\
//       <h2>Logs</h2>\
//       <div style=\"border: 1px solid #ccc; padding: 10px; margin-bottom: 20px;\" width: 200px; height: 60px;\">\
//       <pre id=\"logContent\" style=\"margin: 0; font-size: 12px;\"></pre>\
//       </div>\
//       <script>\
//          function actualizarConteo(){fetch('/get-counter').then(r=>r.text()).then(d=>{document.getElementById('contador').innerText=d;});}\
//          function actualizarLogs(){fetch('/event-log').then(r=>r.text()).then(d=>{document.getElementById('logContent').innerText=d;});}\
//          setInterval(actualizarConteo,1000);\
//          setInterval(actualizarLogs,3000);\
//          actualizarConteo();\
//          actualizarLogs();\
//       </script>\
//    </body></html>";

//     server.send(200, "text/html", html);
//   }

//   void handleSetTimes() {
//     if (server.hasArg("abrir") && server.hasArg("cerrar")) {
//       tiempoAbrir = server.arg("abrir").toInt();
//       tiempoCerrar = server.arg("cerrar").toInt();

//       // Actualizar AMBOS modos
//       modoSimple.setTiempoAbrir(tiempoAbrir);
//       modoSimple.setTiempoCerrar(tiempoCerrar);

//       modoLazo.setTiempoAbrir(tiempoAbrir);
//       modoLazo.setTiempoCerrar(tiempoCerrar);

//       Serial.println("Tiempos actualizados en ambos modos:");
//       Serial.println("Abrir: " + String(tiempoAbrir));
//       Serial.println("Cerrar: " + String(tiempoCerrar));
//     }
//     // server.sendHeader("Location", "/");
//     // server.send(303);
//       handleRoot();
//   }
// };
#pragma once
#include <WebServer.h>
#include "ProcessInterface.hpp"
#include "ModoBarreraSimple.hpp"
#include "ModoBarreraLazo.hpp"
#include "Eventos.hpp"

// Variables globales
extern int tiempoAbrir;
extern int tiempoCerrar;
extern Eventos eventos;
extern int counter;
extern volatile bool flagtostart;
extern int modo;  // 0 = Simple, 1 = Lazo, 2 = Eventos
extern ProcessInterface* modoActual;
extern ModoBarreraSimple modoSimple;
extern ModoBarreraLazo modoLazo;

const char* www_username = "admin";
const char* www_password = "1234";

class WebServerHandler {
public:
  WebServerHandler() {}

  void begin() {
    server.on("/", HTTP_GET, std::bind(&WebServerHandler::handleRoot, this));

    server.on("/start", HTTP_GET, [this]() {
      flagtostart = true;
      server.send(200, "text/plain", "Sistema iniciado manualmente");
      addLogEvent("[START] ");
    });

    server.on("/setTimes", HTTP_POST, [this]() { handleSetTimes(); });

    server.on("/get-counter", HTTP_GET, [this]() {
      server.send(200, "text/plain", String(counter));
    });

    server.on("/reset-counter", HTTP_POST, [this]() {
      if (!server.authenticate(www_username, www_password)) {
        return server.requestAuthentication();
      }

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

    // Endpoint para cambiar el modo (fetch)
    server.on("/set-mode", HTTP_POST, [this]() {
      if (server.hasArg("modo")) {
        int nuevoModo = server.arg("modo").toInt();
        if (nuevoModo == 0) modoActual = &modoSimple;
        else if (nuevoModo == 1) modoActual = &modoLazo;
        else if (nuevoModo == 2) modoActual = &eventos;
        modo = nuevoModo;

        Serial.print("Modo cambiado a: ");
        Serial.println(nuevoModo);
      }
      server.send(200, "text/plain", "OK");
    });

    // Endpoint para cambiar el evento dentro de "Eventos" (fetch)
    server.on("/set-evento", HTTP_POST, [this]() {
      if (server.hasArg("evento")) {
        int nuevoEvento = server.arg("evento").toInt();
        eventos.setEvento(nuevoEvento);
        Serial.print("Evento cambiado a: ");
        Serial.println(nuevoEvento);
      }
      server.send(200, "text/plain", "OK");
    });

    server.begin();
  }

  void handleClient() {
    server.handleClient();
  }

private:
  WebServer server;

  void handleRoot() {
    String html = "<html><head>\
      <style>\
         body{background-color:#141f42;color:white;font-family:Poppins,sans-serif;}\
         .boton-update{background-color:#5A6063;color:white;padding:10px 10px;border:none;border-radius:3px;cursor:pointer;font-size:11px;width:120px;margin-top:10px;}\
         .boton-update:hover{background-color:#2F3234;}\
         .boton-start{background-color:#5A6063;color:white;padding:10px 10px;border:none;border-radius:3px;cursor:pointer;font-size:11px;width:80px;margin-top:15px;}\
         .boton-start:hover{background-color:#2F3234;}\
         .input-open,.input-close{margin-left:20px;width:150px;}\
      </style>\
   </head><body>\
      <h1 style='text-align: center; margin-top: 10px;'>Barrier Simulation</h1>\
      <h2>Modo de Operacion</h2>\
      <label>Selecciona el modo:</label>\
      <select id='modoSelect'>\
        <option value='0'" + String((modo == 0) ? " selected" : "") + ">Barrera Simple</option>\
        <option value='1'" + String((modo == 1) ? " selected" : "") + ">Barrera con Lazo</option>\
        <option value='2'" + String((modo == 2) ? " selected" : "") + ">Eventos (L0-L2)</option>\
      </select>\
      <button class='boton-update' onclick='cambiarModo()'>Cambiar</button>";

    // Mostrar selección de eventos solo si el modo es Eventos
    if (modo == 2) {
      html += "<h2>Selecciona Evento</h2>\
      <label>Evento:</label>\
      <select id='eventoSelect'>\
        <option value='0'" + String((eventos.getEvento() == 0) ? " selected" : "") + ">L0</option>\
        <option value='1'" + String((eventos.getEvento() == 1) ? " selected" : "") + ">L1</option>\
        <option value='2'" + String((eventos.getEvento() == 2) ? " selected" : "") + ">L2</option>\
      </select>\
      <button class='boton-update' onclick='cambiarEvento()'>Cambiar Evento</button>";
    }

    html += "<h2 style='text-align: left;'>Press play to init the test</h2>\
<button class='boton-start' onclick=\"fetch('/start')\">Play</button>\
      <h2>Time settings</h2>\
      <label>Time to open (s):</label>\
      <input type='number' id='abrir' class='input-open' value='" + String(tiempoAbrir) + "'><br><br>\
      <label>Time to close (s):</label>\
      <input type='number' id='cerrar' class='input-close' value='" + String(tiempoCerrar) + "'><br><br>\
      <button class='boton-update' onclick='cambiarTiempos()'>Actualizar</button>\
      <h2>Counts</h2>\
      <div style='border: 1px solid #ccc; padding: 10px; margin-bottom: 20px;'>\
      <span style='font-size: 32px;' id='contador'>0</span>\
      </div>\
      <form method='POST' action='/reset-counter' onsubmit=\"return confirm('¿Seguro que deseas borrar el conteo?');\">\
      <input type='submit' value='Reiniciar Conteo' />\
      </form>\
      <h2>Logs</h2>\
      <div style='border: 1px solid #ccc; padding: 10px; margin-bottom: 20px;' width: 200px; height: 60px;'>\
      <pre id='logContent' style='margin: 0; font-size: 12px;'></pre>\
      </div>\
      <script>\
         function cambiarModo(){\
           const modo=document.getElementById('modoSelect').value;\
           fetch('/set-mode',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'modo='+modo})\
             .then(()=>location.reload());\
         }\
         function cambiarEvento(){\
           const evento=document.getElementById('eventoSelect').value;\
           fetch('/set-evento',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'evento='+evento})\
             .then(()=>location.reload());\
         }\
         function cambiarTiempos(){\
           const abrir=document.getElementById('abrir').value;\
           const cerrar=document.getElementById('cerrar').value;\
           fetch('/setTimes',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'abrir='+abrir+'&cerrar='+cerrar})\
             .then(()=>location.reload());\
         }\
         function actualizarConteo(){fetch('/get-counter').then(r=>r.text()).then(d=>{document.getElementById('contador').innerText=d;});}\
         function actualizarLogs(){fetch('/event-log').then(r=>r.text()).then(d=>{document.getElementById('logContent').innerText=d;});}\
         setInterval(actualizarConteo,1000);\
         setInterval(actualizarLogs,3000);\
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

      // Actualizar AMBOS modos
      modoSimple.setTiempoAbrir(tiempoAbrir);
      modoSimple.setTiempoCerrar(tiempoCerrar);

      modoLazo.setTiempoAbrir(tiempoAbrir);
      modoLazo.setTiempoCerrar(tiempoCerrar);

      Serial.println("Tiempos actualizados en ambos modos:");
      Serial.println("Abrir: " + String(tiempoAbrir));
      Serial.println("Cerrar: " + String(tiempoCerrar));
    }
    server.send(200, "text/plain", "OK");
  }
};

// ========================== DEFINICIÓN DE PINES ============================
#pragma once
#define Relay1 16 //K1 relé
#define Relay2 17 //K2 relé
#define Relay3 22 //K3 relé
#define Relay4 23 //K4 relé
#define ledPin 4  //Led rojo(pausa)
#define ledV   15 //Led verde(ejecutandose)
#define Pause  5  //Boton para pausar el proceso
#define WifiConn 2 //Led para saber si esta conectado al wifi
// ========================== CREDENCIALES WIFI =============================

String ssid = "AccessOne";
String password = "DES1106301E8";

// ========================== CONFIGURACION DE FIREBASE =====================

#define FIREBASE_HOST "testbox-858c9-default-rtdb.firebaseio.com"
#define FIREBASE_AUTH "AIzaSyAmZYTwouA00RAjef_Y4QtPKlngO50p1Ow"

// ========================== OBJETOS DE FIREBASE ===========================

FirebaseConfig config;
FirebaseData fbdo;
FirebaseAuth auth;
String path = "/Conteos";

// ========================== CONFIGURACIÓN DEL TIMER  ======================

volatile int interruptCounter;
int seg = 0;
hw_timer_t* timer = NULL;
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

// ========================== INTERRUPCIÓN TIMER ============================

void IRAM_ATTR onTimer() {
  portENTER_CRITICAL_ISR(&timerMux);
  interruptCounter++;  //Activa bandera para indicar que la interrupcion sucedio
  portEXIT_CRITICAL_ISR(&timerMux);
}

// ========================== INICIALIZACIÓN DEL TIMER ======================

void initTimer() {
  timer = timerBegin(1000000);
  timerAttachInterrupt(timer, &onTimer);
  timerAlarm(timer, 1000000, true, 0); 
}

// ========================== VARIABLES DE CONTROL ==========================

bool wifiConnectedPreviously = false;
volatile bool flagtostart = false;
bool ultimoEstadoPausa = true;
bool pausaActiva = false;
unsigned long timestamp;
int tiempoCerrar = 3;
int tiempoAbrir = 3;
String httpAnswer;
String jsonInfo;
int fechaArr[3];
int horaArr[3];
int epochs = 0;
int etapa = 0;
String fecha;
String hora;
int counter;
int modo;

// ========================== URL OBTENER HORA ==============================

//const char* timezonedb = "http://api.timezonedb.com/v2.1/get-time-zone?key=9W5GP4UHSQYY&format=json&by=zone&zone=America/Mexico_City";


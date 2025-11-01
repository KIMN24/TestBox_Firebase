// // ========================================= PROCESO DE ETAPAS =========================================
// void modo0() {
//   digitalWrite(ledPin, HIGH);
//   actualizarEstadoPausa();            //Verifica si se debe pausar/reanudar

//   if (pausaActiva) return;            //Si está en pausa, salir sin hacer nada

//   switch (etapa) {

//     case 0:
//       Serial.println("ETAPA 1: Cerrando...");
//       RelaysOp();
//       esperar(tiempoAbrir, 1);        //Espera y pasa a etapa 1 si no hay pausa durante esperar()
//       flagtostart;
//       break;


//     case 1:
//       Serial.println("ETAPA 0: Abriendo...");
//       RelaysCl();
//       esperar(tiempoCerrar, 2);       //Espera 5s y pasa a etapa 2.
//       break;

//     case 2:
//       Serial.println("ETAPA 2: Subiendo datos a Firebase...");
//       subiryVerificarInfo();
//       Serial.print("Cuentas actuales: ");
//       Serial.println(counter);
//       etapa = 0;                      //Sube los datos y pasa a etapa 0.
//       break;
//   }
// }

// void modo1() {
//   digitalWrite(ledPin, LOW);
//   esperar(10, 0);
//   //getHour();
//   getDateTimeString();

//   if (horaArr[0] >= 8 && horaArr[0] < 23) {
//     modo = 0;
//   }
// }
void modo0() {
  digitalWrite(ledPin, HIGH);
  actualizarEstadoPausa();

  if (pausaActiva) return;

  switch (etapa) {
    case 0:
      Serial.println("ETAPA 1: Cerrando...");
      RelaysOp();
      esperar(tiempoAbrir, 1);
      break;

    case 1:
      Serial.println("ETAPA 0: Abriendo...");
      RelaysCl();
      esperar(tiempoCerrar, 2);
      break;

    case 2:
      Serial.println("ETAPA 2: Subiendo datos a Firebase...");
      subiryVerificarInfo();
      Serial.print("Cuentas actuales: ");
      Serial.println(counter);
      etapa = 0;
      break;
  }
}
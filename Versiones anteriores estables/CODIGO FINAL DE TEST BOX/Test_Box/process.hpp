// ========================================= PROCESO DE ETAPAS =========================================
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
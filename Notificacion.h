#ifndef NOTIFICACION_H
#define NOTIFICACION_H

#include <Arduino.h>

class Notificacion {
private:

  // --- Pines del Tanque General ---
  const int pinMasaGeneral = 48;
  const int pinBajoGeneral = 46;

  // --- Pines del Tanque Ducha ---
  const int pinMasaShower = 42;
  const int pinBajoShower = 41;

  // --- Pines del Tanque tanktest ---
  const int pinMasaTankTest = 52;
  const int pinMedioTankTest = 50;
  const int pinLLenoTankTest = 49;

  // --- Pin de Salida para la Alerta ---
  const static int pinSirena = 26;  // Pin digital para tus 5V de alarma

  // --- Control de Filtrado (Debounce) ---
  int contadorCiclos = 0;
  const int limiteCiclos = 2;  // Esperar 4 ciclos confirmados para evitar falsos positivos
  bool nivelCriticoDetectado = false;

  // --- Funciones estáticas que contienen nuestras variables ---
  static bool& isNotificacionGeneral() {
    static bool val = true;
    return val;
  }
  static bool& isNotificacionShower() {
    static bool val = true;
    return val;
  }
  static bool& isNotificacionTankTest() {
    static bool val = true;
    return val;
  }
  static String& nombreCriticoDetectado() {
    static String val = "";
    return val;
  }

public:
  Notificacion() {}

  void iniciar() {
    Serial.println("iniciando notificador");
    pinMode(pinSirena, OUTPUT);
    digitalWrite(pinSirena, LOW);

    // Aseguramos que los emisores de masa empiecen apagados (en alta impedancia)
    pinMode(pinMasaGeneral, INPUT);
    pinMode(pinMasaShower, INPUT);
    pinMode(pinMasaTankTest, INPUT);

    pinMode(pinBajoGeneral, INPUT_PULLUP);
    pinMode(pinBajoShower, INPUT_PULLUP);
    pinMode(pinMedioTankTest, INPUT_PULLUP);
    pinMode(pinLLenoTankTest, INPUT_PULLUP);
  }

  void revisarAlertas() {
    //Serial.println("Revisando alertas");
    nivelCriticoDetectado = false;  // Resetear en cada ciclo

    // 1. LEER TANQUE GENERAL (Solo el pin bajo)
    pinMode(pinMasaGeneral, OUTPUT);
    digitalWrite(pinMasaGeneral, LOW);
    delay(50);

    if (digitalRead(pinBajoGeneral) == LOW) {
      if (isNotificacionGeneral()) {
        nivelCriticoDetectado = true;
        nombreCriticoDetectado() = "G";
      }
    }

    pinMode(pinMasaGeneral, INPUT);  // Apagamos el emisor de masa inmediatamente

    // 2. LEER TANQUE DUCHA (Solo el pin bajo)
    pinMode(pinMasaShower, OUTPUT);
    digitalWrite(pinMasaShower, LOW);
    delay(50);

    if (digitalRead(pinBajoShower) == LOW) {
      if (isNotificacionShower()) {
        nivelCriticoDetectado = true;
        nombreCriticoDetectado() = "S";
      }
    }

    pinMode(pinMasaShower, INPUT);  // Apagamos el emisor de masa inmediatamente

    // 3. LEER TANQUE tankTest
    pinMode(pinMasaTankTest, OUTPUT);
    digitalWrite(pinMasaTankTest, LOW);  // CORREGIDO: Tenías pinMasaShower por error
    delay(50);
    bool aguaMedia = (digitalRead(pinMedioTankTest) == LOW);
    bool aguaAlta = (digitalRead(pinLLenoTankTest) == HIGH);  // 12V del amarillo
    if (aguaMedia && aguaAlta ) {
    //if (aguaMedia && aguaAlta || true) {
      if (isNotificacionTankTest()) {
        nivelCriticoDetectado = true;
        nombreCriticoDetectado() = "T";
      }
    }

    pinMode(pinMasaTankTest, INPUT);  // Apagamos el emisor de masa inmediatamente

    // 4. LÓGICA DE FILTRADO DE FALSOS ERRORES (CICLOS)
    if (nivelCriticoDetectado) {
      contadorCiclos++;
    } else {
      contadorCiclos = 0;
      digitalWrite(pinSirena, LOW);
      nombreCriticoDetectado() = "";
    }

    // Si persiste el nivel bajo durante los ciclos indicados, disparamos
    if (contadorCiclos >= limiteCiclos) {
      digitalWrite(pinSirena, HIGH);  // 5V directos a la sirena
      Serial.println("--------------- pipi");
    }
  }

  static void soundNotificacion() {
    isNotificacionShower() = true;
    isNotificacionTankTest() = true;
    isNotificacionTankTest() = true;
  }

  static bool muteNotificacion() {
    if (nombreCriticoDetectado() == "G") {
      isNotificacionGeneral() = false;
      digitalWrite(pinSirena, LOW);
      return true;
    }
    if (nombreCriticoDetectado() == "S") {
      isNotificacionShower() = false;
      digitalWrite(pinSirena, LOW);
      return true;
    }
    if (nombreCriticoDetectado() == "T") {
      isNotificacionTankTest() = false;

      digitalWrite(pinSirena, LOW);
      return true;
    }
    return false;
  }
};

#endif
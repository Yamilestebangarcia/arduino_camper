#ifndef RELE_CALEFACION_H
#define RELE_CALEFACION_H

#include <Arduino.h>

class ReleCalefacion {
  private:
    const int pinBtnA = 38;
    const int pinVT = 19; 
    const int pinRele = 37;
    const int pinSirena = 26;  // Pin digital para tus 5V de alarma

    // Variables volátiles para la interrupción
    volatile unsigned long tiempoInicio = 0;
    volatile bool midiendoPulsacion = false;
    volatile int botonCapturadoAlInicio = 0;
    
    // Variables para el control del temporizador del relé
    volatile unsigned long tiempoRele = 0;
    volatile bool releActivo = false;
    volatile unsigned long tiempoPitido = 0;
    volatile bool pitidoActivo = false;

    static ReleCalefacion* instanciaActual;

    
    static void ISR_atenderMando() {
      if (instanciaActual != nullptr) {
        instanciaActual->atenderMando();
      }
    }

    void atenderMando() {
      if (!midiendoPulsacion) {
        tiempoInicio = millis();
        midiendoPulsacion = true;
        if (digitalRead(pinBtnA) == HIGH) {
          botonCapturadoAlInicio = 1;
        } else {
          botonCapturadoAlInicio = 0; 
        }
        attachInterrupt(digitalPinToInterrupt(pinVT), ISR_atenderMando, FALLING);
      } else {
        unsigned long duracion = millis() - tiempoInicio; 
        if (duracion >= 1500) { 
          if (botonCapturadoAlInicio == 1) {
            Serial.println("\n----------------------------------------");
            Serial.println("[ISR] -> El relé se ha Cerrado (ON)");
            digitalWrite(pinRele, HIGH);
            tiempoRele = millis();         
            releActivo = true;
            digitalWrite(pinSirena, HIGH);  // 5V directos a la sirena
            tiempoPitido=millis();
            pitidoActivo=true; 
            Serial.println("---------------inicio pipi");   
          }
        } 
        botonCapturadoAlInicio = 0;
        midiendoPulsacion = false;
        attachInterrupt(digitalPinToInterrupt(pinVT), ISR_atenderMando, RISING);
      }
    }

  public:
    // Constructor
    ReleCalefacion() {
    }

    // Configuración inicial 
    void iniciar() {
      pinMode(pinBtnA, INPUT);
      pinMode(pinVT, INPUT);
      pinMode(pinRele, OUTPUT);
      digitalWrite(pinRele, LOW);
      pinMode(pinSirena, OUTPUT);
      digitalWrite(pinSirena, LOW);
      instanciaActual = this;
      
      attachInterrupt(digitalPinToInterrupt(pinVT), ISR_atenderMando, RISING);
      Serial.println("Mando activo de encender la calefacción (pulsar 1.5 segundos)");
    }

    // Actualización 
    void actualizar() {
      if (releActivo && (millis() - tiempoRele >= 2000)) {
        digitalWrite(pinRele, LOW); 
        Serial.println("El relé se ha abierto (OFF), Calefación encendida");
        Serial.println("----------------------------------------");
        releActivo = false;
      }
      if (pitidoActivo && (millis() - tiempoPitido >= 1500)) {
        digitalWrite(pinRele, LOW); 
        Serial.println("final pitido");
        pitidoActivo = false;
      }
    }
};

ReleCalefacion* ReleCalefacion::instanciaActual = nullptr;

#endif
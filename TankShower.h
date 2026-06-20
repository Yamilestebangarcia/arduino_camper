#ifndef TANK_SHOWER_H
#define TANK_SHOWER_H


//digitales XK-Y25-V 2
/*
marron 5v +
azul gnd -
amarillo input
*/
//ANALOGICO 1 (vacio)

class TankShower {
private:

  const int pinEmisorMasa = 42;
  const int pinNivelBajoShower = 41;   // analogico
  const int pinNivelMedioShower = 40;  // digital
  const int pinNivelAltoShower = 39;   //digital

public:
  TankShower() {
  }

  iniciar() {
    //analogico
    pinMode(pinEmisorMasa, INPUT);
    pinMode(pinNivelBajoShower, INPUT_PULLUP);

    //digital
    pinMode(pinNivelMedioShower, INPUT);
    pinMode(pinNivelAltoShower, INPUT);
    Serial.println("inicio tank shower");
    return actulizar();
  }

  /*
devuelve:
 
 0 vacio =>A
 1 bajo =>D
 2 medio =>D

*/
  int actulizar() {
       Serial.println("actualizar tank shower");
    // 1. Ponemos el Pin 48 a masa para medir los niveles normales
    pinMode(pinEmisorMasa, OUTPUT);
    digitalWrite(pinEmisorMasa, LOW);
    delay(50);
    //Analogico
    bool bajo = (digitalRead(pinNivelBajoShower) == LOW);

    //digitales
    bool medio = digitalRead(pinNivelMedioShower);
    bool lleno = digitalRead(pinNivelAltoShower);

    // 3. "Apagamos" el emisor
    pinMode(pinEmisorMasa, INPUT);
    //devolvemos el dato

    int depositoShower = -1;
    if (lleno && medio) {
      depositoShower = 2;
    } else if (medio) {
      depositoShower = 1;
    } else if (bajo) {
      depositoShower = 0;
    }


    if (depositoShower != -1) {
      return map(depositoShower, 2, 0, 0, 180);
    }

    return depositoShower;
  }
};
#endif
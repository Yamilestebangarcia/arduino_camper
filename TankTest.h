#ifndef TANK_TANTKTEST_H
#define TANK_TANKTEST_H

/*
rojo 5v +
negro gnd -
marron tierra varilla larga
blanco 12v  primer led vacio
verde 12v   segundo led medio vacio
amarillo 12v  tercer led lleno
*/


class TankTest {

private:

  const int pinEmisorMasa = 52;  // Cable MARRÓN
  const int pinNivelBajo = 51;   // Cable BLANCO
  const int pinNivelMedio = 50;  // Cable VERDE
  const int pinNivelAlto = 49;   // Cable AMARILLO (12V constantes)
  int depositoSucias;

public:
  TankTest() {
  }

  iniciar() {
    pinMode(pinEmisorMasa, INPUT);

    pinMode(pinNivelBajo, INPUT_PULLUP);
    pinMode(pinNivelMedio, INPUT_PULLUP);
    pinMode(pinNivelAlto, INPUT_PULLUP);
    Serial.println("inicio tank test");

    return actulizar();
  }

  /*
    devuelve:
    0 vacio
    1 bajo
    2 medio 
    3 lleno
    */
  int actulizar() {
    // 1. Ponemos el Pin 52 a masa para medir los niveles normales
    pinMode(pinEmisorMasa, OUTPUT);
    digitalWrite(pinEmisorMasa, LOW);
    delay(50);

    // 2. Leemos los pines
    bool aguaBaja = (digitalRead(pinNivelBajo) == LOW);
    bool aguaMedia = (digitalRead(pinNivelMedio) == LOW);
    bool aguaAlta = (digitalRead(pinNivelAlto) == HIGH);  // 12V del amarillo

    // 3. Desconectamos el emisor
    pinMode(pinEmisorMasa, INPUT);


    //devolvemos el dato


    if (aguaBaja && aguaMedia && aguaAlta) {
      depositoSucias = 3;
    } else if (aguaBaja && aguaMedia) {
      depositoSucias = 2;
    } else if (aguaBaja) {
      depositoSucias = 1;
    } else {
      depositoSucias = 0;
    }
    if (depositoSucias == 3) {
    }
  
    Serial.println("Actualizar tank test");
    return map(depositoSucias, 3, 0, 0, 180);
  }

};

#endif
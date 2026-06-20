#ifndef TANK_GENERAL_H
#define TANK_GENERAL_H



//digitales XK-Y25-V
/*
marron 5v +
azul gnd -
amarillo input
*/
//analogico boya de interruptor



class TankGeneral {
private:
  const int pinEmisorMasa = 48;
  const int pinNivelVacioGeneral = 47;  //analogico
  const int pinNivelBajoGeneral = 46;   //digital
  const int pinNivelMedioGeneral = 45;  //digital
  const int pinNivelAltoGeneral = 44;   //digital
  const int pinNivelLLenoGeneral = 43;  //analogico


public:
  TankGeneral() {
  }

  iniciar() {
    //anaolgico
    pinMode(pinEmisorMasa, INPUT);
    pinMode(pinNivelVacioGeneral, INPUT_PULLUP);
    pinMode(pinNivelLLenoGeneral, INPUT_PULLUP);
    //digitales
    pinMode(pinNivelBajoGeneral, INPUT);
    pinMode(pinNivelMedioGeneral, INPUT);
    pinMode(pinNivelAltoGeneral, INPUT);
    Serial.println("inicio tank general");
    return actulizar();
  }

  /*
devuelve:
  
 0 vacio =>A
 1 bajo  =>D
 2 medio =>D
 3 alto  =>D
 4 lleno =>A

*/
  int actulizar() {
       Serial.println("actualizar tank general");
    // 1. Ponemos el Pin 48 a masa para medir los niveles normales
    pinMode(pinEmisorMasa, OUTPUT);
    digitalWrite(pinEmisorMasa, LOW);
    delay(50);

    // 2. Leemos los pines con la lógica correcta para cada uno
    //digitales
    bool bajo = digitalRead(pinNivelBajoGeneral);
    bool medio = digitalRead(pinNivelMedioGeneral);
    bool alto = digitalRead(pinNivelAltoGeneral);

    bool vacio = (digitalRead(pinNivelVacioGeneral) == LOW);
    bool lleno = (digitalRead(pinNivelLLenoGeneral) == LOW);


    // 3. "Apagamos" el emisor
    pinMode(pinEmisorMasa, INPUT);
    //devolvemos el dato

    int depositoGeneral=-1;
    if (lleno && alto && medio && bajo) {
      depositoGeneral = 4;
    } else if (alto && medio && bajo) {
      depositoGeneral = 3;
    } else if (medio && bajo) {
      depositoGeneral = 2;
    } else if (bajo) {
      depositoGeneral = 1;
    } else if (vacio) {
      depositoGeneral = 0;
    }


    
    if(depositoGeneral !=-1) {
      return map(depositoGeneral, 4, 0, 0, 180);
    }
    return depositoGeneral;
  }
};

#endif
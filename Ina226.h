#ifndef INA_226_H
#define INA_226_H

#include <Wire.h>
#include <INA226.h>


class Ina226 {
private:
  INA226 ina;
  uint8_t _direccion;
  float _corrienteMax;
  float _resistencia;
  bool estadoAnterior = false;
public:

  struct DatosINA226 {
    float v;
    float a;
    float p;
    bool error;
  };

  Ina226(uint8_t direccion, float resistencia, float corrienteMax) {
    _direccion = direccion;
    _resistencia = resistencia;
    _corrienteMax = corrienteMax;
  }

  iniciar() {
    Serial.println("inicializado el ina226");
    if (!ina.begin(0x40)) {
      Serial.println("¡Error! No se pudo encontrar el INA226.");
      while (1)
        ;
    }

    ina.calibrate(_resistencia, _corrienteMax);
    ina.configure(INA226_AVERAGES_1024, INA226_BUS_CONV_TIME_1100US, INA226_SHUNT_CONV_TIME_1100US, INA226_MODE_SHUNT_BUS_CONT);
  }

  DatosINA226 getdata(bool activar) {
    DatosINA226 datos;
    datos.error = false;
    if (activar != estadoAnterior) {
      if (activar) {
        ina.calibrate(_resistencia, _corrienteMax);
        ina.configure(INA226_AVERAGES_1024, INA226_BUS_CONV_TIME_1100US, INA226_SHUNT_CONV_TIME_1100US, INA226_MODE_SHUNT_BUS_CONT);
        Serial.println(F(">>> INA226 ACTIVADO"));
      } else {
        ina.configure(INA226_AVERAGES_1024, INA226_BUS_CONV_TIME_1100US, INA226_SHUNT_CONV_TIME_1100US, INA226_MODE_POWER_DOWN);
        Serial.println(F(">>> INA226 DORMIDO"));
      }
      estadoAnterior = activar;
      delay(100);
    }
    if (activar) {
      datos.v = ina.readBusVoltage();
      datos.a = ina.readShuntCurrent();
      datos.p = ina.readBusPower();
    }
    return datos;
  }
};
#endif
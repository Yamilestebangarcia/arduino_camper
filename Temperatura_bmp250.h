#ifndef TEMPERATURA_BMP280_H
#define TEMPERATURA_BMP280_H

#include <Wire.h>
#include <Adafruit_BMP280.h>

class TemperaturaBmp280 {
private:
  Adafruit_BMP280 &bmp;
  bool estadoAnterior = false;

public:
  struct DatosBMP280 {
    float temperatura;
    float presion;
    float altura;
    bool error;
  };


  TemperaturaBmp280(Adafruit_BMP280 &_bmp) : bmp(_bmp) {   

  }

  iniciar(){
    bool status = bmp.begin(0x76); 
    if (!status) {
      Serial.println(F("Error: No se encuentra el BMP280. Revisar dirección 0x76 o 0x77."));
    }
    bmp.setSampling(Adafruit_BMP280::MODE_SLEEP);
    Serial.println("inico bmp280");
  }

  DatosBMP280 getTempPresAlt(bool activar) {
    DatosBMP280 datos;
    datos.error = false;

    // Gestión de energía del sensor
    if (activar != estadoAnterior) {

      if (activar) {
        bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                        Adafruit_BMP280::SAMPLING_X2,
                        Adafruit_BMP280::SAMPLING_X16,
                        Adafruit_BMP280::FILTER_X16,
                        Adafruit_BMP280::STANDBY_MS_500);
        Serial.println(F(">>> BMP280 ACTIVADO"));
      } else {
        bmp.setSampling(Adafruit_BMP280::MODE_SLEEP);
        Serial.println(F(">>> BMP280 DORMIDO"));
      }
      estadoAnterior = activar;
      delay(100); // Tiempo para estabilizar el cambio de modo
    }

    if (activar) {
      datos.temperatura = bmp.readTemperature();
      datos.presion = bmp.readPressure() / 100.0F; // Convertir a hPa
      datos.altura = bmp.readAltitude(1013.25);    // Ajustar según presión local
      Serial.println("---------BMP280 Obteniendo-------");
      // Verificación básica de error
      if (isnan(datos.temperatura) || datos.temperatura < -40) {
        datos.error = true;
      }
    }
    return datos;
  }
};

#endif
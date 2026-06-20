#ifndef TEMPERATURA_DHT_H
#define TEMPERATURA_DHT_H

#include "DHT.h"
//#include "Temperatura_dht.h

#define DHTPIN 53 //define el pin
#define DHTTYPE DHT22
class TemperaturaTh22 {

private:
  DHT &dht;



public:
  struct DatosDHT {
    float temperatura;
    float humedad;
    bool error;  // Para saber si la lectura falló
  };

  TemperaturaTh22(DHT &_dht)
    : dht(_dht) {
  }

  DatosDHT getTempHum(bool activar) {

    DatosDHT datos;
    if (activar) {

      Serial.println("----------DHT 220 OBTENIENDO--------------");
      // --- LECTURA DHT22 ---
      datos.humedad = dht.readHumidity();
      datos.temperatura = dht.readTemperature();
      if (isnan(datos.humedad) || isnan(datos.temperatura)) {
        datos.error = true;
      } else {
        datos.error = false;
      }
    }else{
      Serial.println("----------DHT 220 DETENIDO--------------");
    }
    return datos;
  }
};

#endif

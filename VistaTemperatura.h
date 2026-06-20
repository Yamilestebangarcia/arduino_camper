#ifndef VISTA_TEMPERATURA_H
#define VISTA_TEMPERATURA_H

#include "DHT.h"
#include "VistaBase.h"
#include "Temperatura_dht.h"
#include "Temperatura_bmp250.h"

#define DHTPIN 53
#define DHTTYPE DHT22

class VistaTemperatura : public VistaBase {  // Hereda de VistaBase

private:
  // --- OBJETOS (Referencias) ---
  MCUFRIEND_kbv &tft;
  TouchScreen &ts;
  Adafruit_GFX_Button btnVolver;
  DHT dht;
  TemperaturaTh22 temp;
  Adafruit_BMP280 bmp;
  TemperaturaBmp280 sensorBmp;

  //control
  bool solicitarSalida = false;
  unsigned long ultimaLectura = 0;
  const long intervalo = 10000;
  //interfaz
  const uint16_t blanco = 0xFFFF;
  const uint16_t verdeBtn = 0x2d6c;
  const uint16_t azulFondo = 0xb6dd;

  String temperatura = "--";
  String humedad = "--";
  String presion = "--";
  String altura = "--";



public:
  //constrcutor
  VistaTemperatura(MCUFRIEND_kbv &_tft, TouchScreen &_ts)
    : tft(_tft), ts(_ts), dht(DHTPIN, DHTTYPE), temp(dht), sensorBmp(bmp) {}

  void iniciar() {
    solicitarSalida = false;

    dht.begin();
    sensorBmp.iniciar();
    Serial.println("inicio temperatura");

    auto datosTemp = temp.getTempHum(true);
    auto datosPres = sensorBmp.getTempPresAlt(true);
    if (!datosTemp.error) {
      temperatura = String(datosTemp.temperatura, 1);
      humedad = String(datosTemp.humedad, 0);
    }
    if (!datosPres.error) {
      presion = String(datosPres.presion, 0);
      altura = String(datosPres.altura, 0);
    }


    // --- SECCIÓN TITULO ---
    tft.setTextColor(blanco);
    tft.setTextSize(3);
    tft.setCursor(85, 15);
    tft.print("MONITOR AMBIENTAL");
    // --- SECCIÓN TEMPERATURA (Arrbia Izquierda) ---
    tft.fillRoundRect(15, 55, 220, 100, 10, azulFondo);
    tft.drawRoundRect(15, 55, 220, 100, 10, blanco);  // Marco
    tft.setTextColor(blanco);
    tft.setTextSize(2);
    tft.setCursor(60, 65);
    tft.print("TEMPERATURA");
    tft.setTextSize(7);
    int punto = temperatura.lastIndexOf('.');
    int xpunto = 0;
    if (punto != -1) {
      xpunto = 15;
    }
    tft.setCursor(95 - (temperatura.length() * 20) + xpunto, 90);
    tft.print(temperatura);
    tft.setTextSize(2);
    tft.print(" o");  // Usamos 'o' pequeña como símbolo de grado

    // --- SECCIÓN HUMEDAD (Arriba Derecha) ---
    tft.fillRoundRect(245, 55, 220, 100, 10, azulFondo);
    tft.drawRoundRect(245, 55, 220, 100, 10, blanco);  // Marco
    tft.setTextSize(2);
    tft.setCursor(313, 65);
    tft.print("HUMEDAD");
    tft.setTextSize(7);
    tft.setCursor(340 - (humedad.length() * 20), 90);
    tft.print(humedad);
    tft.setTextSize(2);
    tft.print(" %");

    // --- SECCIÓN TEMPERATURA (Abajo Izquierda) ---
    tft.fillRoundRect(15, 165, 220, 100, 10, azulFondo);
    tft.drawRoundRect(15, 165, 220, 100, 10, blanco);  // Marco
    tft.setTextColor(blanco);
    tft.setTextSize(2);
    tft.setCursor(85, 175);
    tft.print("PRESION");
    tft.setTextSize(7);

    tft.setCursor(95 - (presion.length() * 20), 200);
    tft.print(presion);
    tft.setTextSize(2);
    tft.print(" hPa");  // Usamos 'o' pequeña como símbolo de grado

    // --- SECCIÓN Altura (Arriba Derecha) ---
    tft.fillRoundRect(245, 165, 220, 100, 10, azulFondo);
    tft.drawRoundRect(245, 165, 220, 100, 10, blanco);  // Marco
    tft.setTextSize(2);
    tft.setCursor(320, 175);
    tft.print("ALTURA");
    tft.setTextSize(7);
    tft.setCursor(340 - (altura.length() * 20), 200);
    tft.print(altura);
    tft.setTextSize(2);
    tft.print(" M");

    // --- BOTÓN VOLVER ---
    btnVolver.initButton(&tft, 240, 295, 160, 45, blanco, verdeBtn, blanco, (char *)"VOLVER", 2);
    btnVolver.drawButton();
  }

  void actualizar() override {
    TSPoint p = ts.getPoint();
    pinMode(A2, OUTPUT);  // Ajusta según tus pines XM
    pinMode(A3, OUTPUT);  // Ajusta según tus pines YP

    if (p.z > 50 && p.z < 1000) {
      // Mapeo de coordenadas (usa los mismos valores que en PanelControl)
      int16_t x_px = map(p.y, 940, 150, 0, 480);
      int16_t y_px = map(p.x, 910, 200, 0, 320);

      if (btnVolver.contains(x_px, y_px)) {
        solicitarSalida = true;
      }
    }

    unsigned long tiempoActual = millis();

    if (tiempoActual - ultimaLectura >= intervalo) {
      ultimaLectura = tiempoActual;
      Serial.println("Actualizar temperatura");
      auto datosTemp = temp.getTempHum(true);
      auto datosPres = sensorBmp.getTempPresAlt(true);

      actualizarVistaDatos(datosTemp, datosPres);
    }
  }

  bool debeCerrar() override {
    if (solicitarSalida) {
      temp.getTempHum(false);
      sensorBmp.getTempPresAlt(false);
    }

    return solicitarSalida;
  }


private:

  void actualizarVistaDatos(TemperaturaTh22::DatosDHT datosTemp, TemperaturaBmp280::DatosBMP280 datosPres) {

    if (!datosTemp.error) {
      temperatura = String(datosTemp.temperatura, 1);
      humedad = String(datosTemp.humedad, 0);
    }
    // --- SECCIÓN TEMPERATURA (Arrbia Izquierda) ---
    tft.fillRoundRect(15, 55, 220, 100, 10, azulFondo);
    tft.drawRoundRect(15, 55, 220, 100, 10, blanco);  // Marco
    tft.setTextColor(blanco);
    tft.setTextSize(2);
    tft.setCursor(60, 65);
    tft.print("TEMPERATURA");
    tft.setTextSize(7);
    int punto = temperatura.lastIndexOf('.');
    int xpunto = 0;
    if (punto != -1) {
      xpunto = 15;
    }
    tft.setCursor(95 - (temperatura.length() * 20) + xpunto, 90);
    tft.print(temperatura);
    tft.setTextSize(2);
    tft.print(" o");  // Usamos 'o' pequeña como símbolo de grado

    // --- SECCIÓN HUMEDAD (Arriba Derecha) ---
    tft.fillRoundRect(245, 55, 220, 100, 10, azulFondo);
    tft.drawRoundRect(245, 55, 220, 100, 10, blanco);  // Marco
    tft.setTextSize(2);
    tft.setCursor(313, 65);
    tft.print("HUMEDAD");
    tft.setTextSize(7);
    tft.setCursor(340 - (humedad.length() * 20), 90);
    tft.print(humedad);
    tft.setTextSize(2);
    tft.print(" %");

    // --- SECCIÓN TEMPERATURA (Abajo Izquierda) ---
    tft.fillRoundRect(15, 165, 220, 100, 10, azulFondo);
    tft.drawRoundRect(15, 165, 220, 100, 10, blanco);  // Marco
    tft.setTextColor(blanco);
    tft.setTextSize(2);
    tft.setCursor(85, 175);
    tft.print("PRESION");
    tft.setTextSize(7);
    tft.setCursor(95 - (presion.length() * 20), 200);
    tft.print(presion);
    tft.setTextSize(2);
    tft.print(" hPa");  // Usamos 'o' pequeña como símbolo de grado

    // --- SECCIÓN Altura (Arriba Derecha) ---
    tft.fillRoundRect(245, 165, 220, 100, 10, azulFondo);
    tft.drawRoundRect(245, 165, 220, 100, 10, blanco);  // Marco
    tft.setTextSize(2);
    tft.setCursor(320, 175);
    tft.print("ALTURA");
    tft.setTextSize(7);
    tft.setCursor(340 - (altura.length() * 20), 200);
    tft.print(altura);
    tft.setTextSize(2);
    tft.print(" M");
  }
};

#endif

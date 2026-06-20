#ifndef VISTA_BATERIA_H
#define VISTA_BATERIA_H


#include "VistaBase.h"
#include "Ina226.h"

class VistaBateria : public VistaBase {  // Hereda de VistaBase

private:
  // --- OBJETOS (Referencias) ---
  MCUFRIEND_kbv &tft;
  TouchScreen &ts;
  Adafruit_GFX_Button btnVolver;
  Ina226 inaGeneral; //150A / 75mV (0.0005 Ohms)
  //Ina226 inaBooster; //75A / 75mV (0.001 Ohms)
  // solar 30A / 75mV (0.0025 Ohms)


  //control
  bool solicitarSalida = false;
  unsigned long ultimaLectura = 0;
  const long intervalo = 3000;
  //interfaz
  const uint16_t blanco = 0xFFFF;
  const uint16_t verdeBtn = 0x2d6c;
  const uint16_t azulFondo = 0xb6dd;

  Ina226::DatosINA226 datosGeneral;
  String voltajeBateria = "2.98";
  String amperiosBateria = "2.98";
  String potenciaBateria = "2.98";

  String voltajeBooster = "2.98";
  String amperiosBooster = "2.98";
  String potenciaBooster = "2.98";
  String humedad = "--";
  String presion = "--";




public:
  //constrcutor
  VistaBateria(MCUFRIEND_kbv &_tft, TouchScreen &_ts)
    : tft(_tft), ts(_ts), inaGeneral(0x40,0.0005, 150.0) {}

  void iniciar() {
    Serial.println("inicio bateria");
    solicitarSalida = false;
    inaGeneral.iniciar();
    datosGeneral=inaGeneral.getdata(true);
    // --- SECCIÓN TITULO ---
    tft.setTextColor(blanco);
    tft.setTextSize(3);
    tft.setCursor(110, 15);
    tft.print("MONITOR BATERIA");
  
    actualizarVistaDatos();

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
        inaGeneral.getdata(false);
        solicitarSalida = true;
      }
    }

    unsigned long tiempoActual = millis();

    if (tiempoActual - ultimaLectura >= intervalo) {
      ultimaLectura = tiempoActual;
      datosGeneral=inaGeneral.getdata(true);
      Serial.println("Actualizar bateria");
      actualizarVistaDatos();
    }
  }

  bool debeCerrar() override {
    return solicitarSalida;
  }


private:

  void actualizarVistaDatos() {
    // --- SECCIÓN BANTERIA primero ---
    tft.fillRoundRect(8, 55, 150, 210, 10, azulFondo);
    tft.drawRoundRect(8, 55, 150, 210, 10, blanco);  // Marco
    tft.setTextColor(blanco);
    tft.setTextSize(3);
    tft.setCursor(23, 65);
    tft.print("BATERIA");
    tft.setCursor(23, 115);
    tft.print("V");
    tft.setCursor(58, 115);
    tft.print(datosGeneral.v);
    tft.setCursor(23, 165);
    tft.print("A");
    tft.setCursor(58, 165);
    tft.print(datosGeneral.a);
    tft.setCursor(23, 215);
    tft.print("W");
    tft.setCursor(58, 215);
    tft.print(datosGeneral.p);

    // --- SECCIÓN BUSTER  ---
    tft.fillRoundRect(165, 55, 150, 210, 10, azulFondo);
    tft.drawRoundRect(165, 55, 150, 210, 10, blanco);  // Marco
    tft.setTextSize(3);
    tft.setCursor(178, 65);
    tft.print("BOOSTER");
    tft.setCursor(178, 115);
    tft.print("V");
    tft.setCursor(213, 115);
    tft.print(voltajeBooster);
    tft.setCursor(178, 165);
    tft.print("A");
    tft.setCursor(213, 165);
    tft.print(amperiosBooster);
    tft.setCursor(178, 215);
    tft.print("W");
    tft.setCursor(213, 215);
    tft.print(potenciaBooster);


    // --- SECCIÓN Altura (Arriba Derecha) ---
    tft.fillRoundRect(322, 55, 150, 210, 10, azulFondo);
    tft.drawRoundRect(322, 55, 150, 210, 10, blanco);  // Marco
    tft.setTextSize(3);
    tft.setCursor(355, 65);
    tft.print("SOLAR");
    tft.setCursor(335, 115);
    tft.print("V");
    tft.setCursor(370, 115);
    tft.print(voltajeBooster);
    tft.setCursor(335, 165);
    tft.print("A");
    tft.setCursor(370, 165);
    tft.print(amperiosBooster);
    tft.setCursor(335, 215);
    tft.print("W");
    tft.setCursor(370, 215);
    tft.print(potenciaBooster);
  
  }
};

#endif

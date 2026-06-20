#ifndef VISTA_AGUA_H
#define VISTA_AGUA_H

#include "VistaBase.h"
#include "TankTest.h"
#include "TankGeneral.h"
#include "TankShower.h"

class VistaAgua : public VistaBase {  // Hereda de VistaBase

private:
  // --- OBJETOS (Referencias) ---
  MCUFRIEND_kbv &tft;
  TouchScreen &ts;
  Adafruit_GFX_Button btnVolver;
  bool solicitarSalida = false;
  //interfaz
  const uint16_t blanco = 0xFFFF;
  const uint16_t verdeBtn = 0x2d6c;
  const uint16_t azulAgua = 0x02ff;
  const uint16_t azulFondo = 0xb6dd;
  const uint16_t marronSucia = 0xcba3;
  const uint16_t colorError = 0xF800;
  //LUEGO ESTO SE OBTIENE Y SE BORRA LA VARIABLE



  //LA VARIABLE SE SUSTITUYE POR LA FUNCION


  TankTest nivelTankTest;
  TankGeneral nivelTankGeneral;
  TankShower nivelTankShower;
  //control de actualizacion
  unsigned long ultimaLectura = 0;
  const long intervalo = 10000;
  bool notification = true;
  void fillBottomRoundRect(int x, int y, int w, int h, int r, uint16_t color) {

    if (h == 180 || h == 0) {
      tft.fillRoundRect(x, y, w, h, 10, color);
    } else {
      // 1. Dibujamos el rectángulo redondeado base
      tft.fillRoundRect(x, y, w, h, r, color);

      // 2. Dibujamos un rectángulo normal encima que cubra la mitad superior
      // Esto "rellena" las esquinas redondeadas de arriba volviéndolas rectas
      tft.fillRect(x, y, w, r, color);
    }
  }

  void actualizarVistaDatos(int porcentajeducha, int porcentajeGeneral, int porcentajeSucias) {
    // --- SECCIÓN sucias (central) ---
    //hay que resetear

    Serial.println("actualiza Vista agua");
    //shower
    if(porcentajeducha == -1){
    tft.fillRoundRect(180, 85, 120, 180, 10, azulFondo);
    fillBottomRoundRect(180, 85 , 120, 180 , 10, colorError);
    }else{
    tft.fillRoundRect(180, 85, 120, 180, 10, azulFondo);
    fillBottomRoundRect(180, 85 + porcentajeducha, 120, 180 - porcentajeducha, 10, azulAgua);
    }

    //general
    if (porcentajeGeneral == -1) {
      tft.fillRoundRect(45, 85, 120, 180, 10, azulFondo);
      fillBottomRoundRect(45, 85, 120, 180, 10, colorError);
    } else {
      tft.fillRoundRect(45, 85, 120, 180, 10, azulFondo);
      fillBottomRoundRect(45, 85 + porcentajeGeneral, 120, 180 - porcentajeGeneral, 10, azulAgua);
    }

    //sucias
    tft.fillRoundRect(315, 85, 120, 180, 10, azulFondo);
    fillBottomRoundRect(315, 85 + porcentajeSucias, 120, 180 - porcentajeSucias, 10, marronSucia);
  }
public:
  //constrcutor
  VistaAgua(MCUFRIEND_kbv &_tft, TouchScreen &_ts)
    : tft(_tft), ts(_ts), nivelTankTest(), nivelTankGeneral(), nivelTankShower() {}


  void iniciar() {
    Serial.println("inicio agua");
    int porcentajeSucias = nivelTankTest.iniciar();
    int porcentajeGeneral = nivelTankGeneral.iniciar();
    int porcentajeducha = nivelTankShower.iniciar();

    solicitarSalida = false;

    // --- SECCIÓN TITULO ---
    tft.setTextColor(blanco);
    tft.setTextSize(3);
    tft.setCursor(87, 15);
    tft.print("MONITOR DEPOSITOS");
    /*
    // Una tilde inclinada (diagonal)
      tft.drawLine(xO + 7, yO - 2, xO + 11, yO - 6, blanco);
      tft.drawLine(xO + 8, yO - 2, xO + 12, yO - 6, blanco); // Doble línea para que sea gruesa
    */
    tft.drawLine(294, 11, 298, 6, blanco);
    tft.drawLine(295, 11, 299, 6, blanco);
    tft.drawLine(296, 11, 300, 6, blanco);
    tft.drawLine(297, 11, 301, 6, blanco);

    // --- SECCIÓN general (Derecha) ---
    tft.setTextColor(blanco);
    tft.setTextSize(2);
    tft.setCursor(65, 55);
    tft.print("GENERAL");
    tft.fillRoundRect(45, 85, 120, 180, 10, azulFondo);
    if (porcentajeGeneral == -1) {
      fillBottomRoundRect(45, 85, 120, 180, 10, colorError);
      tft.drawRoundRect(45, 85, 120, 180, 10, blanco);  // Marco
    } else {
      fillBottomRoundRect(45, 85 + porcentajeGeneral, 120, 180 - porcentajeGeneral, 10, azulAgua);
      tft.drawRoundRect(45, 85, 120, 180, 10, blanco);  // Marco
    }


    // --- SECCIÓN ducha (central) ---
    tft.setTextColor(blanco);
    tft.setTextSize(2);
    tft.setCursor(205, 55);
    tft.print("DUCHA");
    tft.fillRoundRect(180, 85, 120, 180, 10, azulFondo);
    if (porcentajeGeneral == -1) {
      fillBottomRoundRect(180, 85, 120, 180, 10, colorError);
      tft.drawRoundRect(180, 85, 120, 180, 10, blanco);  // Marco
    } else {
      fillBottomRoundRect(180, 85 + porcentajeducha, 120, 180 - porcentajeducha, 10, azulAgua);
      tft.drawRoundRect(180, 85, 120, 180, 10, blanco);  // Marco
    }


    // --- SECCIÓN sucias (central) ---
    tft.setTextColor(blanco);
    tft.setTextSize(2);
    tft.setCursor(340, 55);
    tft.print("SUCIAS");
    tft.fillRoundRect(315, 85, 120, 180, 10, azulFondo);
    fillBottomRoundRect(315, 85 + porcentajeSucias, 120, 180 - porcentajeSucias, 10, marronSucia);
    tft.drawRoundRect(315, 85, 120, 180, 10, blanco);  // Marco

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
      int porcentajeSucias = nivelTankTest.actulizar();
      int porcentajeGeneral = nivelTankGeneral.actulizar();
      int porcentajeducha = nivelTankShower.actulizar();
      actualizarVistaDatos(porcentajeducha, porcentajeGeneral, porcentajeSucias);
    }
  }

  bool debeCerrar() override {
    return solicitarSalida;
  }
};
#endif

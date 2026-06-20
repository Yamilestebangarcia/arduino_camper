#ifndef PANEL_CONTROL_H
#define PANEL_CONTROL_H

#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>
#include <TouchScreen.h>
#include "Iconos.h"
#include "VistaBase.h"
#include "VistaTemperatura.h"
#include "VistaAgua.h"
#include "VistaBateria.h"
#include "Notificacion.h"

class PanelControl : public VistaBase {
private:
  MCUFRIEND_kbv &tft;
  TouchScreen &ts;


  // Pines y calibración
  static const int XP = 8, XM = A2, YP = A3, YM = 9;
  const int TS_LEFT = 940, TS_RIGHT = 150, TS_TOP = 910, TS_BOT = 200;

  const unsigned char *listaIconos[4] = { iconoLiquido, iconoTermometro, iconBattery, iconNext };
  Adafruit_GFX_Button botones[4];
  Adafruit_GFX_Button btnMute;
  const char *etiquetas[4] = { "AGUAS", "TEMPERATURA", "BATERIA", "NEXT" };
  const uint16_t colores[4] = { 0xc1c5, 0x2d6c, 0x549a, 0xf4e2 };  //rojo verde azul amarillo

  const int cordBtns[4][2] = { { 140, 120 }, { 340, 120 }, { 140, 240 }, { 340, 240 } };
  const int widthbtb = 160;
  const int heightbtb = 100;
  const uint16_t blanco = 0xFFFF;
  const uint16_t azulFondo = 0xb6dd;


  VistaTemperatura vistaTemp;
  VistaAgua vistaAgua;
  VistaBateria vistaBateria;

  bool isMute = false;
  bool lastIsMute = false;

public:
  VistaBase *vistas[4];
  int seleccion = -1;

  // Constructor corregido
  PanelControl(MCUFRIEND_kbv &_tft, TouchScreen &_ts)
    : tft(_tft),
      ts(_ts),
      vistaTemp(_tft, _ts),
      vistaAgua(_tft, _ts),
      vistaBateria(_tft,_ts) {
    vistas[0] = &vistaAgua;
    vistas[1] = &vistaTemp;
    vistas[2] = &vistaBateria;
    vistas[3] = &vistaTemp;
  }

  void iniciar() override {

    Serial.println("inicio panel control");
    tft.setRotation(1);
    dibujarDegradado(0x141d, 0xcf3f);
    dibujarMenuPrincipal();
  }

  void actualizar() override {

    seleccion = -1;
    TSPoint p = ts.getPoint();
    pinMode(XM, OUTPUT);
    pinMode(YP, OUTPUT);

    if (p.z > 50 && p.z < 1000) {
      int16_t x_px = map(p.y, TS_LEFT, TS_RIGHT, 0, 480);
      int16_t y_px = map(p.x, TS_TOP, TS_BOT, 0, 320);
      if (btnMute.contains(x_px, y_px)) {

        if (isMute) {
          Notificacion::soundNotificacion();
          isMute = false;
        } else {
          isMute = Notificacion::muteNotificacion();
        }

        if (isMute != lastIsMute) {
          updateBtnMute(isMute);
          lastIsMute = isMute;
        }
      }
      for (int i = 0; i < 4; i++) {
        if (botones[i].contains(x_px, y_px)) {
          seleccion = i;  // Indica al .ino qué vista cargar
        }
      }
    }
  }

  void dibujarDegradado(uint16_t colorInicio, uint16_t colorFin) {
    // Extraer componentes R, G, B del color inicial
    uint8_t r1 = (colorInicio >> 11) & 0x1F;
    uint8_t g1 = (colorInicio >> 5) & 0x3F;
    uint8_t b1 = colorInicio & 0x1F;

    // Extraer componentes R, G, B del color final
    uint8_t r2 = (colorFin >> 11) & 0x1F;
    uint8_t g2 = (colorFin >> 5) & 0x3F;
    uint8_t b2 = colorFin & 0x1F;

    for (int i = 0; i < 320; i++) {
      // Interpolar cada componente según la línea actual (i)
      uint8_t r = r1 + (r2 - r1) * i / 320;
      uint8_t g = g1 + (g2 - g1) * i / 320;
      uint8_t b = b1 + (b2 - b1) * i / 320;

      // Recomponer el color en formato RGB565
      uint16_t colorActual = (r << 11) | (g << 5) | b;

      tft.drawFastHLine(0, i, 480, colorActual);
    }
  }

private:
  void dibujarMenuPrincipal() {
    tft.setTextColor(blanco);
    tft.setTextSize(3);
    tft.setCursor(69, 20);
    tft.print("CONTROL DE VEHICULO");
    updateBtnMute(isMute);

    for (int i = 0; i < 4; i++) {
      botones[i].initButton(&tft, cordBtns[i][0], cordBtns[i][1], widthbtb, heightbtb, blanco, colores[i], blanco, (char *)"", 1);
      botones[i].drawButton();
      tft.drawBitmap(cordBtns[i][0] - 20, cordBtns[i][1] - 29, listaIconos[i], 40, 40, blanco);
      tft.setTextSize(2);
      if (strlen(etiquetas[i]) > 10) {
        tft.setCursor(cordBtns[i][0] - (4.7 * strlen(etiquetas[i])) - 11, cordBtns[i][1] + 21);
      } else {
        tft.setCursor(cordBtns[i][0] - (3.7 * strlen(etiquetas[i])) - 10, cordBtns[i][1] + 21);
      }
      tft.print(etiquetas[i]);
    }
  }

  void updateBtnMute(bool isMute) {
    //iconos de sonido
    btnMute.initButton(&tft, 455, 31, 40, 40, azulFondo, azulFondo, azulFondo, (char *)"", 1);
    btnMute.drawButton();
    if (isMute) {
      tft.drawBitmap(435, 11, icoSond, 40, 40, blanco);
    } else {
      tft.drawBitmap(435, 11, iconMute, 40, 40, blanco);
    }
  }
};
#endif
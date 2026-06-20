#include "PanelControl.h"
#include "Notificacion.h"
#include "releCalefacion.h"

MCUFRIEND_kbv tft;
TouchScreen ts(8, A3, A2, 9, 300);

PanelControl *panel;
VistaBase *vistaActual = nullptr;
Notificacion *notificador;
ReleCalefacion calefacion;

unsigned long ultimoTiempoNotificacion = 0;
const unsigned long intervaloNotificacion = 1000;

void setup() {
  delay(1500);
  Serial.begin(9600);
  while (!Serial);
  Serial.println(F("--- SISTEMA INICIADO ---"));
  uint16_t ID = tft.readID();
  tft.begin(ID);
  panel = new PanelControl(tft, ts);
  panel->iniciar();
  vistaActual = panel;
  notificador = new Notificacion();
  notificador->iniciar();
  calefacion.iniciar(); 
}

void loop() {
  vistaActual->actualizar();
  calefacion.actualizar();
  if (vistaActual == panel) {
    int sel = panel->seleccion;
    if (sel != -1) {
      vistaActual = panel->vistas[sel];
      panel->dibujarDegradado(0x141d, 0xcf3f);
      vistaActual->iniciar();
    }
  } 
  else if (vistaActual->debeCerrar()) {
    //no si si esta linea tiene que estar
    panel->dibujarDegradado(0x141d, 0xcf3f);
    vistaActual = panel;
    panel->iniciar(); 
  }

  if (millis() - ultimoTiempoNotificacion >= intervaloNotificacion) {
    notificador->revisarAlertas();
    ultimoTiempoNotificacion = millis(); 
  }

}
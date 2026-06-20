#ifndef VISTA_BASE_H
#define VISTA_BASE_H

class VistaBase {
  public:

    

    virtual ~VistaBase() {}
    virtual void iniciar() = 0;
    virtual void actualizar() = 0; // Obligatorio para todas las vistas
    virtual bool debeCerrar() { return false; } 
};

#endif
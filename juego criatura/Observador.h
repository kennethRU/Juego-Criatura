#pragma once
#include "MovimientoDerechaAbajo.h"
class Observador {
public:
    virtual void notificar(const string& evento) = 0;
    virtual ~Observador() {}
};
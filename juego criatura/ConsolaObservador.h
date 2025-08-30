#pragma once
#include "Observador.h"
class ConsolaObservador : public Observador {
public:
    void notificar(const string& evento) override;
};
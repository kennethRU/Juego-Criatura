#pragma once
#include "Estrategia.h"
const int ANCHO = 10;
const int ALTO = 5;
class MovimientoDerechaAbajo : public EstrategiaMovimiento {
public:
    void mover(int& x, int& y) override {
        if (x < ANCHO - 1) x++;
        else if (y < ALTO - 1) {
            x = 0;
            y++;
        }
    }
};

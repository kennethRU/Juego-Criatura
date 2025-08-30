#pragma once
#include "Criatura.h"
class CriaturaFactory {
public:
    virtual Criatura* crearCriatura(int x, int y) = 0;
    virtual ~CriaturaFactory() {}
};
class HerbivoroFactory : public CriaturaFactory {
public:
    Criatura* crearCriatura(int x, int y) override {
        return new Criatura(x, y, HERBIVORO, new MovimientoDerechaAbajo());
    }
};

class CarnivoroFactory : public CriaturaFactory {
public:
    Criatura* crearCriatura(int x, int y) override {
        return new Criatura(x, y, CARNIVORO, new MovimientoDerechaAbajo());
    }
};

class OmnivoroFactory : public CriaturaFactory {
public:
    Criatura* crearCriatura(int x, int y) override {
        return new Criatura(x, y, OMNIVORO, new MovimientoDerechaAbajo());
    }
};

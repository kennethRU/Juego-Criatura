#pragma once
#include "Recurso.h"
class Criatura {
protected:
    int x, y, energia, edad;
    TipoCriatura tipo;
    EstrategiaMovimiento* estrategia;
public:
    Criatura(int , int , TipoCriatura , EstrategiaMovimiento*);
    virtual ~Criatura();
    virtual void mover();
    virtual bool puedeComer(TipoRecurso r);
    void alimentarPorTipo(TipoRecurso );
    bool estaMuerta() const;
    int getX() const;
    int getY() const;
    TipoCriatura getTipo() const;
    int getEnergia() const;
    int getEdad() const;
    void setPos(int , int );
    char getSimbolo();
    bool puedeReproducir() const;
    Criatura* reproducirse();
    void guardar(ofstream& ) const;
    static Criatura* cargar(ifstream& );
};

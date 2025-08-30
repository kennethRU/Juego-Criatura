#pragma once
#include "ConsolaObservador.h"
enum TipoCriatura { HERBIVORO, CARNIVORO, OMNIVORO };
enum TipoRecurso { PLANTA, CARNE, AGUA };
class Recurso {
    int x, y;
    TipoRecurso tipo;
public:
    Recurso(int x, int y, TipoRecurso );
    int getX() const;
    int getY() const;
    TipoRecurso getTipo() const;
    char getSimbolo() const;
    void guardar(ofstream& ) const;
    static Recurso* cargar(ifstream& );
};

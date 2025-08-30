#include "Recurso.h"

Recurso::Recurso(int x, int y, TipoRecurso t) : x(x), y(y), tipo(t) {}
int Recurso::getX() const { return x; }
int Recurso::getY() const { return y; }
TipoRecurso Recurso::getTipo() const { return tipo; }
char Recurso::getSimbolo() const {
    switch (tipo) {
    case PLANTA: return 'P';
    case CARNE: return 'M';
    case AGUA: return 'A';
    }
    return '?';
}
void Recurso::guardar(ofstream& ofs) const {
    ofs << x << ' ' << y << ' ' << tipo << '\n';
}
Recurso* Recurso::cargar(ifstream& ifs) {
    int x, y, t;
    ifs >> x >> y >> t;
    if (ifs.fail()) return nullptr;
    return new Recurso(x, y, static_cast<TipoRecurso>(t));
}
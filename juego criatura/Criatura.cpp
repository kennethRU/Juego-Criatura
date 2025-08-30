#include "Criatura.h"

Criatura::Criatura(int x, int y, TipoCriatura t, EstrategiaMovimiento* e): x(x), y(y), tipo(t), energia(50), edad(0), estrategia(e) {}
Criatura::~Criatura() { delete estrategia; }
void Criatura::mover() {
    estrategia->mover(x, y);
    energia -= 5;  // gasta energia cuando se mueve y no ha consumido nada de recurso
    edad++;
}
bool Criatura::puedeComer(TipoRecurso r) {
    if (tipo == HERBIVORO) return r == PLANTA || r == AGUA;
    if (tipo == CARNIVORO) return r == CARNE || r == AGUA;
    if (tipo == OMNIVORO) return true;
    return false;
}

void Criatura::alimentarPorTipo(TipoRecurso tipoRecurso) {
    switch (tipoRecurso) {
    case PLANTA: energia += 20; break;
    case CARNE: energia += 30; break;
    case AGUA: energia += 15; break;
    }
}

bool Criatura::estaMuerta() const { return energia <= 0; }
int Criatura::getX() const { return x; }
int Criatura::getY() const { return y; }
TipoCriatura Criatura::getTipo() const { return tipo; }
int Criatura::getEnergia() const { return energia; }
int Criatura::getEdad() const { return edad; }
void Criatura::setPos(int nx, int ny) { x = nx; y = ny; }

char Criatura::getSimbolo()  {
    switch (tipo) {
    case HERBIVORO: return 'H';
    case CARNIVORO: return 'C';
    case OMNIVORO: return 'O';
    }
    return '?';
}

bool Criatura::puedeReproducir() const {
    return edad >= 2 && energia >= 10;
}

Criatura* Criatura::reproducirse() {
    if (!puedeReproducir()) return nullptr;
    energia -= 30;  // para esto se gasta energia
    edad = 0;
    return new Criatura(x, y, tipo, new MovimientoDerechaAbajo());//nae en la misma pos
}

void Criatura::guardar(ofstream& salida) const {
    salida << x << ' ' << y << ' ' << tipo << ' ' << energia << ' ' << edad << '\n';
}

Criatura* Criatura::cargar(ifstream& entrada) {
    int x, y, t, energia, edad;
    entrada >> x >> y >> t >> energia >> edad;
    if (entrada.fail()) return nullptr;
    Criatura* c = new Criatura(x, y, static_cast<TipoCriatura>(t), new MovimientoDerechaAbajo());
    c->energia = energia;
    c->edad = edad;
    return c;
}
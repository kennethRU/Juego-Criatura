#include "Entorno.h"

Entorno::~Entorno() {
    for (auto c : criaturas) delete c;
    for (auto r : recursos) delete r;
}

void Entorno::agregarObservador(Observador* obs) {
    observadores.push_back(obs);
}

void Entorno::notificarObservadores(const string& evento) {
    for (auto obs : observadores)
        obs->notificar(evento);
}

void Entorno::agregarCriatura(Criatura* c) {
    criaturas.push_back(c);
}

void Entorno::agregarRecurso(Recurso* r) {
    recursos.push_back(r);
}

void Entorno::agregarRecursoAleatorio() {
    int x = rand() % ANCHO;
    int y = rand() % ALTO;
    int tipo = rand() % 3;
    if (!hayCriaturaEn(x, y) && !hayRecursoEn(x, y))
        recursos.push_back(new Recurso(x, y, static_cast<TipoRecurso>(tipo)));
}

bool Entorno::hayCriaturaEn(int x, int y) {
    for (auto c : criaturas)
        if (c->getX() == x && c->getY() == y) return true;
    return false;
}

bool Entorno::hayRecursoEn(int x, int y) {
    for (auto r : recursos)
        if (r->getX() == x && r->getY() == y) return true;
    return false;
}

Recurso* Entorno::getRecursoEn(int x, int y) {
    for (auto r : recursos)
        if (r->getX() == x && r->getY() == y) return r;
    return nullptr;
}

bool Entorno::hayOtraCriaturaEn(int x, int y, Criatura* actual) {
    for (auto c : criaturas)
        if (c != actual && c->getX() == x && c->getY() == y) return true;
    return false;
}

void Entorno::avanzarTick() {
    ticks++;
    vector<Criatura*> nuevasCriaturas;

    for (auto c : criaturas) {
        Recurso* recurso = getRecursoEn(c->getX(), c->getY());
        if (recurso && c->puedeComer(recurso->getTipo())) {
            TipoRecurso tipoConsumido = recurso->getTipo();
            c->alimentarPorTipo(tipoConsumido);
            // eliminar recurso consumido
            eliminarRecurso(recurso);
            notificarObservadores(string(1, c->getSimbolo()) + " comio en (" + to_string(c->getX()) + ", " + to_string(c->getY()) + ")");

            // regenerar recurso en otro sitio
            for (int i = 0; i < 100; ++i) {
                int nx = rand() % ANCHO;
                int ny = rand() % ALTO;
                if (!hayCriaturaEn(nx, ny) && !hayRecursoEn(nx, ny)) {
                    recursos.push_back(new Recurso(nx, ny, tipoConsumido));
                    break;
                }
            }
        }

        int prevX = c->getX(), prevY = c->getY();
        c->mover();
        if (hayOtraCriaturaEn(c->getX(), c->getY(), c)) {
            c->setPos(prevX, prevY);
        }

        Criatura* hijo = c->reproducirse();
        if (hijo != nullptr) {
            nuevasCriaturas.push_back(hijo);
            notificarObservadores(string(1, c->getSimbolo()) + " se reprodujo en (" + to_string(hijo->getX()) + ", " + to_string(hijo->getY()) + ")");
        }
    }

    for (auto nc : nuevasCriaturas) {
        bool ubicado = false;
        for (int dx = -1; dx <= 1 && !ubicado; dx++) {
            for (int dy = -1; dy <= 1 && !ubicado; dy++) {
                int nx = nc->getX() + dx;
                int ny = nc->getY() + dy;
                if (nx >= 0 && nx < ANCHO && ny >= 0 && ny < ALTO &&
                    !hayCriaturaEn(nx, ny) && !hayRecursoEn(nx, ny)) {
                    nc->setPos(nx, ny);
                    criaturas.push_back(nc);
                    ubicado = true;
                }
            }
        }
        if (!ubicado) {

            delete nc;
        }
    }

    //cuando una cruatura muere da recursos
    for (auto it = criaturas.begin(); it != criaturas.end();) {
        if ((*it)->estaMuerta()) {
            Recurso* carne = new Recurso((*it)->getX(), (*it)->getY(), CARNE);
            recursos.push_back(carne);
            notificarObservadores(string(1, (*it)->getSimbolo()) + " murio en (" + to_string((*it)->getX()) + ", " + to_string((*it)->getY()) + ")");
            delete* it;
            it = criaturas.erase(it);
        }
        else {
            ++it;
        }
    }

    // da recursos cada 3 ticks para que el juego no termine taj rapido
    if (ticks % 3 == 0) {
        agregarRecursoAleatorio();
    }
}

void Entorno::eliminarRecurso(Recurso* r) {
    for (auto it = recursos.begin(); it != recursos.end(); ++it) {
        if (*it == r) {
            delete* it;
            recursos.erase(it);
            break;
        }
    }
}

void Entorno::imprimirMapa() {
    cout << "=============================\n";
    cout << "Mapa (tick " << ticks << "):\n";

    for (auto c : criaturas) {
        if (!c->estaMuerta()) {
            cout << "Vida del " << c->getSimbolo() << ": " << c->getEnergia() << '\n';
        }
    }
    cout << "=============================\n";

    for (int y = 0; y < ALTO; y++) {
        for (int x = 0; x < ANCHO; x++) {
            bool impreso = false;
            for (auto c : criaturas) {
                if (c->getX() == x && c->getY() == y && !c->estaMuerta()) {
                    cout << c->getSimbolo();
                    impreso = true;
                    break;
                }
            }
            if (!impreso) {
                for (auto r : recursos) {
                    if (r->getX() == x && r->getY() == y) {
                        cout << r->getSimbolo();
                        impreso = true;
                        break;
                    }
                }
            }
            if (!impreso) cout << '.';
        }
        cout << '\n';
    }
}

void Entorno::guardarEstado(const string& n) {
    string nombreArchivo = n + ".txt";
    ofstream ofs(nombreArchivo);
    if (!ofs) {
        cout << "Error al guardar el archivo.\n";
        return;
    }
    ofs << ticks << '\n';
    ofs << criaturas.size() << '\n';
    for (auto c : criaturas)
        c->guardar(ofs);
    ofs << recursos.size() << '\n';
    for (auto r : recursos)
        r->guardar(ofs);
    ofs.close();
    cout << "Estado guardado correctamente.\n";
}

void Entorno::cargarEstado(const string& n) {
    string nombreArchivo = n + ".txt";
    ifstream ifs(nombreArchivo);
    if (!ifs) {
        cout << "Error al cargar el archivo";
        return;
    }
    // Limpiar estado actual
    for (auto c : criaturas) delete c;
    for (auto r : recursos) delete r;
    criaturas.clear();
    recursos.clear();

    ifs >> ticks;
    int nCriaturas;
    ifs >> nCriaturas;
    for (int i = 0; i < nCriaturas; i++) {
        Criatura* c = Criatura::cargar(ifs);
        if (c) criaturas.push_back(c);
    }
    int nRecursos;
    ifs >> nRecursos;
    for (int i = 0; i < nRecursos; i++) {
        Recurso* r = Recurso::cargar(ifs);
        if (r) recursos.push_back(r);
    }
    ifs.close();
    cout << "Estado cargado correctamente";
}



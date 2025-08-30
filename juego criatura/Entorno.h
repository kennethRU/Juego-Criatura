#pragma once
#include "CriaturaFactory.h"
class Entorno {
    vector<Criatura*> criaturas;
    vector<Recurso*> recursos;
    vector<Observador*> observadores;
    int ticks = 0;
    int energiaTotal = 1000;  // total de energia disponible

public:
    virtual ~Entorno();
    void agregarObservador(Observador* );
    void notificarObservadores(const string& );
    void agregarCriatura(Criatura* );
    void agregarRecurso(Recurso* );
    void agregarRecursoAleatorio();
    bool hayCriaturaEn(int , int );
    bool hayRecursoEn(int , int );
    Recurso* getRecursoEn(int , int );
    bool hayOtraCriaturaEn(int , int , Criatura* );
    void avanzarTick();
    void eliminarRecurso(Recurso* );
    void imprimirMapa();
    void guardarEstado(const string& );
    void cargarEstado(const string& );
};

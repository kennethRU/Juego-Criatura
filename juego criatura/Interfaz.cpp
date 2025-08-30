#include "Interfaz.h"

void Interfaz::menu() {
    Entorno* entorno=new Entorno();

    ConsolaObservador* obs=new ConsolaObservador();
    entorno->agregarObservador(obs);

    HerbivoroFactory hf;
    CarnivoroFactory cf;
    OmnivoroFactory of;

    srand(time(nullptr));

    entorno->agregarCriatura(hf.crearCriatura(0, 0));
    entorno->agregarCriatura(cf.crearCriatura(5, 2));
    entorno->agregarCriatura(of.crearCriatura(9, 4));

    entorno->agregarRecurso(new Recurso(2, 2, PLANTA));
    entorno->agregarRecurso(new Recurso(3, 1, AGUA));
    entorno->agregarRecurso(new Recurso(7, 3, CARNE));

    int opcion = 0;
    while (opcion != 5) {
        cout << "\nMenu:\n";
        cout << "1 Avanzar tick\n";
        cout << "2 Mostrar mapa\n";
        cout << "3 Guardar estado\n";
        cout << "4 Cargar estado\n";
        cout << "5 Salir\n";
        cout << "\nLeyenda: H=Herbivoros, C=Carnivoros, O=Omnivoros, P=Planta, M=Carne, A=Agua\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
        case 1:
            entorno->avanzarTick();
            entorno->imprimirMapa();  
            break;
        case 2:
            entorno->imprimirMapa();
            break;
        case 3: {
            cout << "Nombre archivo para guardar (el txt se agrega automaticamente): ";
            string archivo;
            cin >> archivo;
            entorno->guardarEstado(archivo);
            break;
        }
        case 4: {
            cout << "Nombre archivo para cargar (el txt se agrega automaticamente): ";
            string archivo;
            cin >> archivo;
            entorno->cargarEstado(archivo);
            entorno->imprimirMapa();
            break;
        }
        case 5:
            cout << "Saliendo del programa\n";
            break;
        default:
            cout << "Opcion no valida\n";
        }
    }
}

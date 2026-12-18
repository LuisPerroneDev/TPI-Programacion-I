#include <iostream>
#include "salir.h"
#include "funciones.h"
#include "menu.h"


using namespace std;

void opcionSalir(){
    char opcion;
    cout << "Estas seguro que deseas salir? S (si) / N (no)" << endl;
    cin >> opcion;

    if(opcion == 'S' || opcion == 's'){
        cout << "Saliendo..." << endl;
    }
    else if(opcion == 'N' || opcion == 'n'){
        cout << "Volviendo al menu..." << endl;
        limpiarPantalla();
        Menu();
    }
    else{
        cout << "Opcion Incorrecta, por favor inserte Y o N." << endl;
        opcionSalir();
    }
}

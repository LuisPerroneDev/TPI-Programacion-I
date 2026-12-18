#include <iostream>
#include "creditos.h"
#include "funciones.h"
#include "menu.h"

using namespace std;

void creditos()
{
    limpiarPantalla();
    cout << endl;
    cout << "========== CREDITOS ==========" << endl;
    cout << endl;

    cout << "Integrante del grupo 7:" << endl;
    cout << endl;

    cout << "- Luis Bernardo Perrone" << endl;
    cout << "- Legajo 34982" << endl;
    cout << "- Nombre del grupo: El huérfano del Necronomicón" << endl  << endl  << endl  << endl;
    cout << endl << endl << "Presione una tecla para volver al menu... " << endl;
    pausarPantalla();
}

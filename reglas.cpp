#include <iostream>
#include "reglas.h"
#include "funciones.h"
#include "menu.h"

using namespace std;

void reglas()
{
    limpiarPantalla();
    cout << endl;
    cout << "========== REGLAS ==========" << endl;
    cout << endl;

    cout << "Dispones de 15 invocaciones." << endl;
    cout << "Debes sellar los 5 demonios." << endl;
    cout << endl;

    cout << "Baramos: numeros iguales." << endl;
    cout << "Dracolord: suma 7." << endl;
    cout << "Darck: numeros consecutivos." << endl;
    cout << "WhiteKing: suma mayor o igual a 10." << endl;
    cout << "Lazamanus: doble 5 o doble 6." << endl;
    cout << endl;
    cout << endl << endl << "Presione una tecla para volver al menu... " << endl;
    pausarPantalla();
}

#include <iostream>
#include "estadisticas.h"
#include "funciones.h"
#include "menu.h"

using namespace std;

void mostrarEstadisticas(int &totalPartidas, int &victorias, int &derrotas, int &mejorInvocacion, std::string &mejorJugador, bool &hayVictoria){
    limpiarPantalla();
    cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl << endl;
    if(hayVictoria){
        cout << endl << mejorJugador << " fue quien selló a los 5 demonios más rápidamente en " << mejorInvocacion << " invocaciones.";

        cout << endl << "TOTAL DE PARTIDAS: " << totalPartidas;
        cout << endl << "TOTAL DE VICTORIAS: " << victorias;
        cout << endl << "TOTAL DE DERROTAS: " << derrotas;
    }
    else{
        cout << "Todavia no hay partidas ganadas.";
    }
    cout << endl << endl << "Presione una tecla para volver al menu... " << endl;
    pausarPantalla();

}

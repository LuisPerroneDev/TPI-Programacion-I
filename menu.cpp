#include <iostream>
#include "funciones.h"
#include "jugar.h"
#include "reglas.h"
#include "creditos.h"
#include "estadisticas.h"
#include "salir.h"
#include "rlutil.h"


using namespace std;

void mostrarMenu()
{
    cout << "=================================" << endl;
    rlutil::setColor(rlutil::BLUE);
    cout << "      LOS CINCO DEMONIOS" << endl;
    rlutil::setColor(rlutil::BLACK);
    cout << "=================================" << endl;
    cout << "1 - JUGAR" << endl;
    cout << "2 - ESTADÍSTICAS" << endl;
    cout << "3 - CRÉDITOS" << endl;
    cout << "4 - REGLAS" << endl;
    cout << "0 - SALIR" << endl;
    cout << endl;

}

int Menu(){
    srand(time(0));
    rlutil::setBackgroundColor(rlutil::DARKGREY);
    rlutil::setColor(rlutil::BLACK);
    int opcionMenu;

    int totalPartidas = 0;
    int victorias = 0;
    int derrotas = 0;
    int mejorInvocacion;
    string mejorJugador;
    bool hayVictoria = true;

    do{
        system("cls");

        mostrarMenu();
        rlutil::setColor(rlutil::WHITE);
        cout << "Ingrese una opción: ";
        rlutil::setColor(rlutil::BLACK);
        cin >> opcionMenu;

        switch(opcionMenu){
            case 0:
                opcionSalir();
            break;
            case 1:
                jugarPartida(opcionMenu, totalPartidas, victorias, derrotas, mejorInvocacion, mejorJugador, hayVictoria);
            break;
            case 2:
                mostrarEstadisticas(totalPartidas, victorias, derrotas, mejorInvocacion, mejorJugador, hayVictoria);
            break;
            case 3:
                creditos();
            break;
            case 4:
                reglas();
            break;
            default:
                rlutil::setColor(rlutil::RED);
                cout << "Opción incorrecta" << endl;
                rlutil::setColor(rlutil::BLACK);

    }
    system("pause");
    }while(opcionMenu != 0);
    return 0;
}

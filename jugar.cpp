#include <iostream>
#include "jugar.h"
#include "funciones.h"
#include "menu.h"
#include "rlutil.h"

using namespace std;

void introduccion()
{
    cout << endl;
    cout << "=================================" << endl;
    rlutil::setColor(rlutil::BLUE);
    cout << "      LOS CINCO DEMONIOS" << endl;
    rlutil::setColor(rlutil::BLACK);
    cout << "=================================" << endl;
    cout << endl;
    rlutil::setColor(rlutil::WHITE);
    cout << "El Necronomicón fue abierto." << endl;
    cout << "Cinco demonios escaparon." << endl;
    cout << "Tu misioón es sellarlos." << endl;
    cout << "Dispones de 15 invocaciones." << endl;
    rlutil::setColor(rlutil::BLACK);
    cout << endl;
}

string pedirNombreJugador(){
    string nombreJugador;
    cout << "Ingrese el nombre del descendiente: ";
    cin >> nombreJugador;

    return nombreJugador;
}

int lanzarDados(){

    return rand() % 6 + 1;
}

void tirarDados(int dados[], int cantDados){
    for(int i = 0; i<cantDados; i++){
        dados[i]= lanzarDados();
    }
}


void dibujarDado(int cara, int columna, int fila)
{
    string arriba = "       ";
    string medio  = "       ";
    string abajo  = "       ";

    if (cara == 2 || cara == 3) {
        arriba = " X     ";
        abajo  = "     X ";
    }
    if (cara >= 4) {
        arriba = " X   X ";
        abajo  = " X   X ";
    }
    if (cara == 1 || cara == 3 || cara == 5) {
        medio = "   X   ";
    }
    if (cara == 6) {
        medio = " X   X ";
    }

    rlutil::locate(columna, fila);
    cout << "  +-------+" << endl;
    rlutil::locate(columna, fila + 1);
    cout << " /       /|" << endl;
    rlutil::locate(columna, fila + 2);
    cout << "+-------+ |" << endl;
    rlutil::locate(columna, fila + 3);
    cout << "|" << arriba << "| |" << endl;
    rlutil::locate(columna, fila + 4);
    cout << "|" << medio << "| |" << endl;
    rlutil::locate(columna, fila + 5);
    cout << "|" << abajo << "|/" << endl;
    rlutil::locate(columna, fila + 6);
    cout << "+-------+" << endl;
}

void mostrarDados(int dados[], int cantDados, int fila)
{
    rlutil::hidecursor();
    for (int paso = 0; paso < 10; paso++) {
        for (int i = 0; i < cantDados; i++) {
            int cara = (paso + i) % 6 + 1;
            dibujarDado(cara, 1 + 13 * i, fila);
        }
        rlutil::msleep(50 + 10 * paso);
    }

    for (int i = 0; i < cantDados; i++) {
        dibujarDado(dados[i], 1 + 13 * i, fila);
    }
    rlutil::locate(1, fila + 8);
    rlutil::showcursor();
}

void jugarPartida(int opcionMenu, int &totalPartidas, int &victorias, int &derrotas, int &mejorInvocacion, std::string &mejorJugador, bool &hayVictoria){
    system("cls");
    const int INVOCACIONES = 15;
    string nombreJugador;
    int tiradasRestantes, invocacionActual = 1;
    const int CANT_DEMONIOS = 5;
    bool estadosDemonios[CANT_DEMONIOS] = {true, true, true, true, true};
    int tiradaDados[2];
    int tiradaDadosDemonio[3];
    tiradasRestantes = INVOCACIONES - invocacionActual;

    if(opcionMenu == 1){

        introduccion();
        nombreJugador = pedirNombreJugador();

        while(invocacionActual <= INVOCACIONES && hayDemoniosLibres(estadosDemonios, CANT_DEMONIOS)){

        mostrarPantallaTurno(invocacionActual, INVOCACIONES, tiradasRestantes, nombreJugador, estadosDemonios, CANT_DEMONIOS);
        tirarDados(tiradaDados, 2);
        mostrarResolucionTurno(invocacionActual, INVOCACIONES, tiradasRestantes, nombreJugador, tiradaDados, estadosDemonios, CANT_DEMONIOS, tiradaDadosDemonio);

        invocacionActual ++;
        tiradasRestantes = INVOCACIONES - invocacionActual;
        }

        if( hayDemoniosLibres(estadosDemonios, CANT_DEMONIOS) || juegaDemonio(tiradaDadosDemonio)){
            derrota(nombreJugador, estadosDemonios, CANT_DEMONIOS, tiradaDadosDemonio);
            totalPartidas ++;
            derrotas ++;
        }
        else{
            victoria(nombreJugador, invocacionActual - 1, INVOCACIONES);
            totalPartidas ++;
            victorias ++;
            if(!hayVictoria){
                mejorInvocacion = invocacionActual;
                mejorJugador = nombreJugador;
                hayVictoria = false;
        }
            else if(invocacionActual < mejorInvocacion){
                mejorInvocacion = invocacionActual;
                mejorJugador = nombreJugador;
        }
        }
    }
system("pause >nul");
}

void mostrarPantallaTurno(int invocacionActual, int totalInvocaciones, int tiradasRestantes, std::string nombreJugador, bool estadoSigilios[], int cantDemonios){
    system("cls");

    rlutil::setColor(rlutil::BLUE);
    cout << "LOS CINCO DEMONIOS" << endl;
    rlutil::setColor(rlutil::BLACK);
    cout << endl << "-----------------------------------" << endl;

    cout << "Invocacion " << invocacionActual << " de " << totalInvocaciones << " (quedan " << tiradasRestantes << " tiradas)" << endl;

    rlutil::setColor(rlutil::BLUE);
    cout << endl << "DESCENDIENTE: " << nombreJugador << endl;
    rlutil::setColor(rlutil::BLACK);

    rlutil::setColor(rlutil::BLUE);
    cout << endl << "ESTADO DE LOS SIGILIOS: " << endl;
    rlutil::setColor(rlutil::BLACK);

    mostrarEstadoSigilios(estadoSigilios, cantDemonios);

    cout << endl << "-----------------------------------" << endl;

    cout << "Presione una tecla para tirar los dados... " << endl;

    system("pause >nul");


    }

void mostrarEstadoSigilios(bool selladoDemonios[], int cantSellados){

    if(!selladoDemonios[0]){
        rlutil::setColor(rlutil::WHITE);
        cout << "[ SELLADO ]";
        rlutil::setColor(rlutil::BLACK);
        cout << " Baramos - Sombra del Fuego " << endl;
    }
    else{
        rlutil::setColor(rlutil::LIGHTGREEN);
        cout << "[ LIBRE ]";
        rlutil::setColor(rlutil::BLACK);
        cout << " Baramos - Sombra del Fuego " << endl;
    }

    if(!selladoDemonios[1]){
        rlutil::setColor(rlutil::WHITE);
        cout << "[ SELLADO ]";
        rlutil::setColor(rlutil::BLACK);
        cout << " Dracolord - Sombra del Agua" << endl;
    }
    else{
        rlutil::setColor(rlutil::LIGHTGREEN);
        cout << "[ LIBRE ]";
        rlutil::setColor(rlutil::BLACK);
        cout << " Dracolord - Sombra del Agua" << endl;
    }

    if(!selladoDemonios[2]){
        rlutil::setColor(rlutil::WHITE);
        cout << "[ SELLADO ]";
        rlutil::setColor(rlutil::BLACK);
        cout << " Darck - Sombra de la Tierra" << endl;
    }
    else{
        rlutil::setColor(rlutil::LIGHTGREEN);
        cout << "[ LIBRE ]";
        rlutil::setColor(rlutil::BLACK);
        cout << " Darck - Sombra de la Tierra" << endl;
    }

    if(!selladoDemonios[3]){
        rlutil::setColor(rlutil::WHITE);
        cout << "[ SELLADO ]";
        rlutil::setColor(rlutil::BLACK);
        cout << " WhiteKing - Sombra del Aire" << endl;
    }
    else{
        rlutil::setColor(rlutil::LIGHTGREEN);
        cout << "[ LIBRE ]";
        rlutil::setColor(rlutil::BLACK);
        cout << " WhiteKing - Sombra del Aire" << endl;

    }

    if(!selladoDemonios[4]){
        rlutil::setColor(rlutil::WHITE);
        cout << "[ SELLADO ]";
        rlutil::setColor(rlutil::BLACK);
        cout << " Lazamanus - Sombra Mayor" << endl;

    }
    else{
        rlutil::setColor(rlutil::LIGHTGREEN);
        cout << "[ LIBRE ]";
        rlutil::setColor(rlutil::BLACK);
        cout << " Lazamanus - Sombra Mayor" << endl;
    }

}

void mostrarResolucionTurno(int invocacionActual, int totalInvocaciones, int tiradasRestantes, std::string nombreJugador, int tiradaDados[2], bool demoniosLibres[], int demonios, int tiradaDadosDemonio[3]){
    system("cls");
    int vec_combinaciones[3];
    int posicionCombinaciones = 0;

    rlutil::setColor(rlutil::BLUE);
    cout << "LOS CINCO DEMONIOS" << endl;
    rlutil::setColor(rlutil::BLACK);
    cout << endl << "-----------------------------------" << endl;

    cout << "Invocacion " << invocacionActual << " de " << totalInvocaciones << " (quedan " << tiradasRestantes << " tiradas)" << endl;

    rlutil::setColor(rlutil::BLUE);
    cout << endl << "DESCENDIENTE: " << nombreJugador << endl;
    rlutil::setColor(rlutil::BLACK);
    rlutil::setColor(rlutil::WHITE);
    cout << endl << "--- INVOCACION " << invocacionActual << " - RESULTADO --- " << endl;
    rlutil::setColor(rlutil::BLACK);

    cout << endl << "Tirada de dados:" << endl;

    mostrarDados(tiradaDados, 2, 11);
    cargarCombinacionesDisponibles(tiradaDados, demoniosLibres, vec_combinaciones, posicionCombinaciones, tiradasRestantes, tiradaDadosDemonio);

    system("pause >nul");
}

void cargarCombinacionesDisponibles(int tiradaDados[2], bool demoniosLibres[], int vec_combinaciones[], int &posicionCombinaciones, int tiradasRestantes, int tiradaDadosDemonio[3]){

    int opcionElegida, demonioElegido;

    if(demoniosLibres[0] && esSombraDeFuego(tiradaDados)){
        vec_combinaciones[posicionCombinaciones] = 0;
        posicionCombinaciones++;

    }

    if(demoniosLibres[1] && esSombraDelAgua(tiradaDados)){
        vec_combinaciones[posicionCombinaciones] = 1;
        posicionCombinaciones++;

       }

    if(demoniosLibres[2] && esSombraDeLaTierra(tiradaDados)){
        vec_combinaciones[posicionCombinaciones] = 2;
        posicionCombinaciones++;

    }

    if(demoniosLibres[3] && esSombraDelAire(tiradaDados)){
        vec_combinaciones[posicionCombinaciones] = 3;
        posicionCombinaciones++;

    }
    if(demoniosLibres[4] && esSombraMayor(tiradaDados)){
        vec_combinaciones[posicionCombinaciones] = 4;
        posicionCombinaciones++;

    }

    if(posicionCombinaciones == 0){
        cout << "La tirada no cumple ninguna combinación de los demonios libres." << endl << " La invocación falla." << endl;
        juegaDemonio(tiradaDadosDemonio, 22);
        cout << endl << endl << "Tiradas restantes: " << tiradasRestantes;
        cout << endl << endl << "Presione una tecla para tirar los dados... " << endl;

    }
    else if(posicionCombinaciones == 1){
        demonioElegido = vec_combinaciones[0];
        rlutil::setColor(rlutil::WHITE);
        switch(demonioElegido){
        case 0:
            cout << "Baramos ha sido SELLADO";
            demoniosLibres[demonioElegido] = false;
        break;
        case 1:
            cout << "Dracolord ha sido SELLADO";
            demoniosLibres[demonioElegido] = false;
        break;
        case 2:
            cout << "Darck ha sido SELLADO";
            demoniosLibres[demonioElegido] = false;
        break;
        case 3:
            cout << "WhiteKing ha sido SELLADO";
            demoniosLibres[demonioElegido] = false;
        break;
        case 4:
            cout << "Lazamanus ha sido SELLADO";
            demoniosLibres[demonioElegido] = false;
        break;
        }
        rlutil::setColor(rlutil::BLACK);
    }
    else{
        mostrarCombinacionesDisponibles(vec_combinaciones, posicionCombinaciones);
        cout << endl << "Que sigilio deseas apagar?: ";
        cin >> opcionElegida;
        demonioElegido = vec_combinaciones[opcionElegida - 1];

        rlutil::setColor(rlutil::WHITE);
        switch(demonioElegido){

        case 0:
            cout << "Baramos ha sido SELLADO";
            demoniosLibres[demonioElegido] = false;
        break;
        case 1:
            cout << "Dracolord ha sido SELLADO";
            demoniosLibres[demonioElegido] = false;
        break;
        case 2:
            cout << "Darck ha sido SELLADO";
            demoniosLibres[demonioElegido] = false;
        break;
        case 3:
            cout << "WhiteKing ha sido SELLADO";
            demoniosLibres[demonioElegido] = false;
        break;
        case 4:
            cout << "Lazamanus ha sido SELLADO";
            demoniosLibres[demonioElegido] = false;
        break;
        }
        rlutil::setColor(rlutil::BLACK);

        }
}


void mostrarCombinacionesDisponibles(int vec_combinaciones[], int &posicionCombinaciones){

        cout << "Combinaciones cumplidas: " << endl;

        for(int i=0; i<posicionCombinaciones; i++){
        cout << i + 1 << " - ";

        if(vec_combinaciones[i] == 0){
            cout << " Baramos (par)" << endl;
        }
        else if(vec_combinaciones[i] == 1){
            cout << " Dracolord (suma = 7)" << endl;
        }
        else if(vec_combinaciones[i] == 2){
            cout << " Darck (escalera)" << endl;
        }
        else if(vec_combinaciones[i] == 3){
            cout << " WhiteKing (suma >= 10)" << endl;
        }
        else if(vec_combinaciones[i] == 4){
            cout << " Lazamanus (doble 6)" << endl;
        }
    }
}


bool esSombraDeFuego(int dados[2]){
        return dados[0] == dados[1];

}

bool esSombraDelAgua(int dados[2]){
        return dados[0] + dados[1] == 7;

}

bool esSombraDeLaTierra(int dados[2]){
        return dados[0] == dados[1] + 1 || dados[0] == dados[1] - 1;

}

bool esSombraDelAire(int dados[2]){
        return dados[0] + dados[1] >= 10;

}

bool esSombraMayor(int dados[2]){
        return (dados[0] == 6 && dados[1] == 6) || (dados[0] == 5 && dados[1] == 5);

}

bool hayDemoniosLibres(bool estadoDemonios[], int cantDemonios){
    for(int i = 0; i < cantDemonios; i++){
        if(estadoDemonios[i] == true){
            return true;
        }
    }
    return false;

}

bool juegaDemonio(int dadosDemonio[3], int filaTitulo){
    if (filaTitulo == 1) {
        rlutil::cls();
    }
    rlutil::locate(1, filaTitulo);
    cout << "Lazamanus hace su invocación: " << endl << endl;
    tirarDados(dadosDemonio, 3);
    mostrarDados(dadosDemonio, 3, filaTitulo + 2);
    if(dadosDemonio[0] == 6 && dadosDemonio[1] == 6 && dadosDemonio[2] == 6){
        return true;
    }
    else{
            rlutil::setColor(rlutil::WHITE);
        cout << "Lazamanus no ha logrado atraparte, sigue invocando en nombre de la familia Dieser." << endl << endl;
        rlutil::setColor(rlutil::BLACK);

        return false;
    }
}

void victoria(std::string nombre, int invocacionesUsadas, int invocacionesTotales)
{
    limpiarPantalla();
    cout << endl;
    rlutil::setColor(rlutil::YELLOW);

    cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl << "AMANECER. EL RITUAL ESTÁ COMPLETO. " << endl <<
    "Los cinco sigilos se apagaron uno tras otro. " << endl <<
    "El Necronomicón se cerró por sí­ solo y volvió a sellarse. " <<
    nombre << " sobrevivió a la noche más larga de su vida." << endl <<
    endl << "Los Antiguos no regresaron... por ahora." << endl <<
    endl << "FIN DE LA PARTIDA - VICTORIA Sellaste a los 5 demonios Invocaciones utilizadas: " << invocacionesUsadas << " de " << invocacionesTotales;
    cout << endl << endl << "Presione una tecla para volver al menu... " << endl;
    pausarPantalla();
    rlutil::setColor(rlutil::BLACK);


}

void derrota(std::string nombre, bool estadoSigilios[], int cantDemonios, int tiradaDadosDemonio[3])
{
    limpiarPantalla();

    if(juegaDemonio(tiradaDadosDemonio)){
        cout << endl;
        rlutil::setColor(rlutil::RED);
        cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl << "  Lazamanus encerró a " << nombre << " entre las páginas del libro, " << endl <<
        "donde ahora custodiará el Necronomicón hasta que otro descendiente repita el ritual." << endl;
        cout << endl << "FIN DE LA PARTIDA - DERROTADO POR LAZAMANUS" << endl;
        rlutil::setColor(rlutil::BLACK);
    }

    else{
        cout << endl;
        rlutil::setColor(rlutil::RED);
        cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl << "AMANECE Y LOS SIGILOS SIGUEN BRILLANDO."
        << endl << endl << nombre <<  " no logró completar el ritual a tiempo." << endl << "Las sombras restantes lo arrastraron entre las páginas del libro, "
        << endl << "donde ahora custodiará el Necronomicón hasta que otro descendiente repita el ritual." << endl;

        cout << endl << "FIN DE LA PARTIDA - DERROTA 15 invocaciones agotadas" << endl;
        cout << endl;
        mostrarEstadoSigilios(estadoSigilios, cantDemonios);
        rlutil::setColor(rlutil::BLACK);
    }
    cout << endl << endl << "Presione una tecla para volver al menu... " << endl;
    pausarPantalla();
}

#pragma once

int lanzarDados();
void tirarDados(int dados[2]);
void mostrarDados(int dados[], int cantDados, int fila);
void introduccion();
std::string pedirNombreJugador();
void victoria(std::string nombre, int invocacionesUsadas, int invocacionesTotales);
void derrota(std::string nombre, bool estadoSigilios[], int cantDemonios, int tiradaDadosDemonio[3]);
void mostrarPantallaTurno(int invocacionActual, int totalInvocaciones, int tiradasRestantes, std::string nombreJugador, bool estadoSigilios[], int cantDemonios);
void mostrarEstadoSigilios(bool selladoDemonios[], int cantSellados);
void mostrarCombinacionesDisponibles(int vec_combinaciones[], int &posicionCombinaciones);
void cargarCombinacionesDisponibles(int tiradaDados[2], bool demoniosLibres[], int vec_combinaciones[], int &posicionCombinaciones, int tiradasRestantes, int tiradaDadosDemonio[3]);
void mostrarResolucionTurno(int invocacionActual, int totalInvocaciones, int tiradasRestantes, std::string nombreJugador, int tiradaDados[2], bool demoniosLibres[], int demonios, int tiradaDadosDemonio[3]);
bool esSombraDeFuego(int dados[2]);
bool esSombraDelAgua(int dados[2]);
bool esSombraDeLaTierra(int dados[2]);
bool esSombraDelAire(int dados[2]);
bool esSombraMayor(int dados[2]);
bool hayDemoniosLibres(bool estadoDemonios[], int cantDemonios);
bool juegaDemonio(int dadosDemonio[3], int filaTitulo = 1);
void jugarPartida(int opcionMenu, int &totalPartidas, int &victorias, int &derrotas, int &mejorInvocacion, std::string &mejorJugador, bool &hayVictoria);

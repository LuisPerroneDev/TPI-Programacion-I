#include <iostream>
#include <ctime>
#include "funciones.h"
#include "menu.h"
#include "jugar.h"
#include "rlutil.h"

using namespace std;

int main()
{
    rlutil::setConsoleTitle("Los cinco demonios");

    srand(time(0));

    Menu();

    return 0;
}

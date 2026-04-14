#include "../include/devices.h"
#include "../include/dominio.h"
#include "../include/factory.h"
#include "../include/escena.h"
#include "../include/ControlHub.h"
#include "../src/menu.cpp"



int main(){
    auto hub = make_shared<CentralHub>();

    // Devices Menu
    Menu menuDisp("Dispositivos", "\033[33m");
    menuDisp.addOption("Agregar", [&](){ /* lógica */ });
    menuDisp.addOption("Borrar", [&](){ /* lógica */ });
    menuDisp.addOption("Volver", [](){ });

    // Main menu
    Menu menuPrincipal("Smart Home System", "\033[34m"); // title and color
    menuPrincipal.addOption("Mostrar estado", [&](){ hub->printState(); });
    menuPrincipal.addOption("Gestionar dispositivos", [&](){ menuDisp.userInteraction(); });
    menuPrincipal.addOption("Salir", [](){ });


    menuPrincipal.userInteraction();
    return 0;
}


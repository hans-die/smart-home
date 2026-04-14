#include "include/devices.h"
#include "include/dominio.h"
#include "include/factory.h"
#include "include/escena.h"
#include "include/ControlHub.h"

int main() {
    // ========================================================================
    // 1. CREAR FACTORIES
    // ========================================================================
    LampFactory lampFactory;
    AlarmFactory alarmFactory;
    ThermoFactory thermoFactory;

    // ========================================================================
    // 2. CREAR DISPOSITIVOS CON LAS FACTORIES
    // ========================================================================

    // --- Planta Baja - Cocina ---
    DeviceData d1 = {1, "Luz Principal", "Philips", 80};
    DeviceData d2 = {1.1, "Luz Mesada", "Xiaomi", 60};       // MultiColorLamp
    DeviceData d3 = {2, "Termostato Cocina", "LG", 22};

    auto luzCocina       = shared_ptr<Dispositivo>(lampFactory.createDevice(d1));
    auto luzMesada       = shared_ptr<Dispositivo>(lampFactory.createDevice(d2));
    auto termoCocina     = shared_ptr<Dispositivo>(thermoFactory.createDevice(d3));

    // --- Planta Baja - Living ---
    DeviceData d4 = {1, "Luz Principal", "Samsung", 100};     // Mismo nombre que en Cocina (distinto dominio)
    DeviceData d5 = {1.1, "Luz RGB Techo", "Philips", 70};
    DeviceData d6 = {2, "Termostato Living", "Carrier", 24};
    DeviceData d7 = {3, "Alarma Humo", "Honeywell", 0};

    auto luzLiving       = shared_ptr<Dispositivo>(lampFactory.createDevice(d4));
    auto luzRGBLiving    = shared_ptr<Dispositivo>(lampFactory.createDevice(d5));
    auto termoLiving     = shared_ptr<Dispositivo>(thermoFactory.createDevice(d6));
    auto alarmaHumo      = shared_ptr<Dispositivo>(alarmFactory.createDevice(d7));

    // --- Planta Baja - Baño PB ---
    DeviceData d8 = {1, "Luz Espejo", "Osram", 50};
    DeviceData d9 = {2, "Termostato Piso", "LG", 28};

    auto luzBanoPB       = shared_ptr<Dispositivo>(lampFactory.createDevice(d8));
    auto termoBanoPB     = shared_ptr<Dispositivo>(thermoFactory.createDevice(d9));

    // --- Planta Baja - Garage ---
    DeviceData d10 = {1, "Luz Garage", "Philips", 100};
    DeviceData d11 = {3, "Alarma Movimiento", "Ring", 0};
    DeviceData d12 = {3, "Alarma Incendio", "Honeywell", 0};

    auto luzGarage       = shared_ptr<Dispositivo>(lampFactory.createDevice(d10));
    auto alarmaMovGarage = shared_ptr<Dispositivo>(alarmFactory.createDevice(d11));
    auto alarmaIncGarage = shared_ptr<Dispositivo>(alarmFactory.createDevice(d12));

    // --- Piso 1 - Habitacion Principal ---
    DeviceData d13 = {1, "Luz Principal", "Philips", 40};     // Mismo nombre otra vez, otro dominio
    DeviceData d14 = {1.1, "Velador Izq", "Xiaomi", 20};
    DeviceData d15 = {1.1, "Velador Der", "Xiaomi", 20};
    DeviceData d16 = {2, "Termostato Habitacion", "Carrier", 21};
    DeviceData d17 = {3, "Alarma Movimiento", "Ring", 0};     // Mismo nombre que garage, distinto dominio

    auto luzHabPrincipal = shared_ptr<Dispositivo>(lampFactory.createDevice(d13));
    auto veladorIzq      = shared_ptr<Dispositivo>(lampFactory.createDevice(d14));
    auto veladorDer      = shared_ptr<Dispositivo>(lampFactory.createDevice(d15));
    auto termoHab        = shared_ptr<Dispositivo>(thermoFactory.createDevice(d16));
    auto alarmaMovHab    = shared_ptr<Dispositivo>(alarmFactory.createDevice(d17));

    // --- Piso 1 - Baño Suite ---
    DeviceData d18 = {1, "Luz Espejo", "Osram", 60};          // Mismo nombre que baño PB
    DeviceData d19 = {1.1, "Luz Ducha", "Xiaomi", 30};

    auto luzEspejoBano   = shared_ptr<Dispositivo>(lampFactory.createDevice(d18));
    auto luzDucha        = shared_ptr<Dispositivo>(lampFactory.createDevice(d19));

    // --- Piso 1 - Habitacion Chicos ---
    DeviceData d20 = {1.1, "Luz RGB Techo", "Xiaomi", 90};
    DeviceData d21 = {1, "Velador", "Philips", 30};
    DeviceData d22 = {2, "Termostato Chicos", "LG", 23};

    auto luzRGBChicos    = shared_ptr<Dispositivo>(lampFactory.createDevice(d20));
    auto veladorChicos   = shared_ptr<Dispositivo>(lampFactory.createDevice(d21));
    auto termoChicos     = shared_ptr<Dispositivo>(thermoFactory.createDevice(d22));

    // --- Exterior - Patio ---
    DeviceData d23 = {1, "Luz Patio", "Philips", 100};
    DeviceData d24 = {3, "Alarma Perimetral", "Ajax", 0};

    auto luzPatio        = shared_ptr<Dispositivo>(lampFactory.createDevice(d23));
    auto alarmaPerimetral= shared_ptr<Dispositivo>(alarmFactory.createDevice(d24));

    // --- Exterior - Pileta ---
    DeviceData d25 = {1.1, "Luz Pileta", "Xiaomi", 50};
    DeviceData d26 = {2, "Termostato Agua", "Peisa", 26};

    auto luzPileta       = shared_ptr<Dispositivo>(lampFactory.createDevice(d25));
    auto termoAgua       = shared_ptr<Dispositivo>(thermoFactory.createDevice(d26));

    // ========================================================================
    // 3. CREAR DOMINIOS (estructura de arbol profunda)
    // ========================================================================
    //  Casa
    //  ├── PlantaBaja
    //  │   ├── Cocina
    //  │   ├── Living
    //  │   ├── BanoPB
    //  │   └── Garage
    //  ├── Piso1
    //  │   ├── HabitacionPrincipal
    //  │   │   └── BanoSuite
    //  │   └── HabitacionChicos
    //  └── Exterior
    //      ├── Patio
    //      └── Pileta

    auto casa        = make_shared<Dominio>("Casa");
    auto plantaBaja  = make_shared<Dominio>("PlantaBaja");
    auto piso1       = make_shared<Dominio>("Piso1");
    auto exterior    = make_shared<Dominio>("Exterior");

    auto cocina      = make_shared<Dominio>("Cocina");
    auto living      = make_shared<Dominio>("Living");
    auto banoPB      = make_shared<Dominio>("BanoPB");
    auto garage      = make_shared<Dominio>("Garage");

    auto habPrincipal = make_shared<Dominio>("HabitacionPrincipal");
    auto banoSuite    = make_shared<Dominio>("BanoSuite");
    auto habChicos    = make_shared<Dominio>("HabitacionChicos");

    auto patio       = make_shared<Dominio>("Patio");
    auto pileta      = make_shared<Dominio>("Pileta");

    // ========================================================================
    // 4. CONSTRUIR ARBOL — agregar dispositivos a dominios
    // ========================================================================
    cocina->add(luzCocina);
    cocina->add(luzMesada);
    cocina->add(termoCocina);

    living->add(luzLiving);
    living->add(luzRGBLiving);
    living->add(termoLiving);
    living->add(alarmaHumo);

    banoPB->add(luzBanoPB);
    banoPB->add(termoBanoPB);

    garage->add(luzGarage);
    garage->add(alarmaMovGarage);
    garage->add(alarmaIncGarage);

    habPrincipal->add(luzHabPrincipal);
    habPrincipal->add(veladorIzq);
    habPrincipal->add(veladorDer);
    habPrincipal->add(termoHab);
    habPrincipal->add(alarmaMovHab);

    banoSuite->add(luzEspejoBano);
    banoSuite->add(luzDucha);

    habChicos->add(luzRGBChicos);
    habChicos->add(veladorChicos);
    habChicos->add(termoChicos);

    patio->add(luzPatio);
    patio->add(alarmaPerimetral);

    pileta->add(luzPileta);
    pileta->add(termoAgua);

    // Armar jerarquia de dominios
    plantaBaja->add(cocina);
    plantaBaja->add(living);
    plantaBaja->add(banoPB);
    plantaBaja->add(garage);

    habPrincipal->add(banoSuite);  // BanoSuite es subdominio de HabitacionPrincipal

    piso1->add(habPrincipal);
    piso1->add(habChicos);

    exterior->add(patio);
    exterior->add(pileta);

    casa->add(plantaBaja);
    casa->add(piso1);
    casa->add(exterior);

    // ========================================================================
    // 5. HUB CENTRAL
    // ========================================================================
    auto hub = make_shared<CentralHub>();
    hub->setRoot(casa);

    cout << "============================================================" << endl;
    cout << "   ESTADO INICIAL — TODA LA CASA APAGADA" << endl;
    cout << "============================================================" << endl;
    hub->printState();

    // ========================================================================
    // 6. TESTEAR ADD DUPLICADO (mismo nombre en mismo dominio)
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   TEST: Agregar dispositivo con nombre duplicado" << endl;
    cout << "============================================================" << endl;
    DeviceData dDup = {1, "Luz Principal", "Genérica", 10};
    auto luzDuplicada = shared_ptr<Dispositivo>(lampFactory.createDevice(dDup));
    cocina->add(luzDuplicada);  // Deberia fallar: ya existe "Luz Principal" en Cocina

    // ========================================================================
    // 7. ACTIVAR DISPOSITIVOS INDIVIDUALMENTE
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   TEST: Activar dispositivos individuales" << endl;
    cout << "============================================================" << endl;
    luzCocina->activate();
    luzRGBLiving->activate();
    alarmaPerimetral->activate();
    termoHab->activate();

    cout << endl << "--- Estado parcial despues de activaciones individuales ---" << endl;
    hub->printState();

    // ========================================================================
    // 8. ACTIVAR TODO UN DOMINIO
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   TEST: activateAll() en Garage" << endl;
    cout << "============================================================" << endl;
    garage->activateAll();

    cout << endl << "--- Estado del Garage ---" << endl;
    garage->show(0);

    // ========================================================================
    // 9. DESACTIVAR TODO UN DOMINIO
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   TEST: deactivateAll() en Garage" << endl;
    cout << "============================================================" << endl;
    garage->deactivateAll();

    cout << endl << "--- Estado del Garage ---" << endl;
    garage->show(0);

    // ========================================================================
    // 10. ACTIVATE/DEACTIVATE SELECTED
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   TEST: activateSelected en Living (solo luces)" << endl;
    cout << "============================================================" << endl;
    living->activateSelected({"Luz Principal", "Luz RGB Techo"});

    cout << endl << "--- Estado del Living ---" << endl;
    living->show(0);

    cout << endl << "============================================================" << endl;
    cout << "   TEST: deactivateSelected en Living (solo Luz Principal)" << endl;
    cout << "============================================================" << endl;
    living->deactivateSelected({"Luz Principal"});

    cout << endl << "--- Estado del Living ---" << endl;
    living->show(0);

    // ========================================================================
    // 11. EDIT STATE
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   TEST: editState — cambiar termostato del living a 18 grados" << endl;
    cout << "============================================================" << endl;
    living->editState("Termostato Living", 18, "Carrier", "Termostato Living", true);

    cout << endl << "--- Estado del Living ---" << endl;
    living->show(0);

    // ========================================================================
    // 12. CHANGE COLOR en MultiColorLamp
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   TEST: Cambiar color de Luz Mesada (MultiColorLamp)" << endl;
    cout << "============================================================" << endl;
    // Necesitamos castear porque change_color es propio de MultiColorLamp
    auto luzMesadaMulti = dynamic_cast<MultiColorLamp*>(luzMesada.get());
    if (luzMesadaMulti) {
        luzMesadaMulti->activate();
        luzMesadaMulti->change_color("Orange");
        luzMesadaMulti->change_color("Yellow");
        luzMesadaMulti->change_color("Rojo");  // Color no disponible
    }

    // ========================================================================
    // 13. TERMOSTATO CON OVERLOAD activate(int)
    // ========================================================================
    // cout << endl << "============================================================" << endl;
    // cout << "   TEST: Termostato con activate(int)" << endl;
    // cout << "============================================================" << endl;
    // auto termoPtr = dynamic_cast<Termostato*>(termoCocina.get());
    // if (termoPtr) {
    //     termoPtr->activate(25);        // Temperatura valida
    //     termoPtr->activate(5);         // Fuera de rango
    //     termoPtr->activate(35);        // Fuera de rango
    // }

    // ========================================================================
    // 14. REMOVE
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   TEST: Remove — sacar Alarma Incendio del Garage" << endl;
    cout << "============================================================" << endl;
    cout << "--- Garage ANTES ---" << endl;
    garage->show(0);
    garage->remove(alarmaIncGarage);
    cout << "--- Garage DESPUES ---" << endl;
    garage->show(0);

    // Test remove de algo que no existe
    cout << endl << "TEST: Remove de algo que no existe:" << endl;
    garage->remove(alarmaIncGarage);  // Ya no esta

    // ========================================================================
    // 15. ACTIVAR DOMINIO COMPLETO (recursivo via Composite)
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   TEST: activate() en Piso1 (recursivo — activa todo)" << endl;
    cout << "============================================================" << endl;
    piso1->activate();

    cout << endl << "--- Estado Piso1 ---" << endl;
    piso1->show(0);

    // ========================================================================
    // 16. ESCENA "Noche" — apagar luces, bajar termos, prender alarmas
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   ESCENA: 'Noche'" << endl;
    cout << "============================================================" << endl;

    auto escenaNoche = make_shared<Escena>("Noche");

    // Cocina: apagar todo
    escenaNoche->agregar_Instruccion("Cocina", {"Luz Principal", "Philips", false, 0});
    escenaNoche->agregar_Instruccion("Cocina", {"Luz Mesada", "Xiaomi", false, 0});
    escenaNoche->agregar_Instruccion("Cocina", {"Termostato Cocina", "LG", false, 18});

    // Living: apagar luces, bajar termo
    escenaNoche->agregar_Instruccion("Living", {"Luz Principal", "Samsung", false, 0});
    escenaNoche->agregar_Instruccion("Living", {"Luz RGB Techo", "Philips", false, 0});
    escenaNoche->agregar_Instruccion("Living", {"Termostato Living", "Carrier", true, 20});

    // Habitacion Principal: veladores bajos, termo a 21
    escenaNoche->agregar_Instruccion("HabitacionPrincipal", {"Luz Principal", "Philips", false, 0});
    escenaNoche->agregar_Instruccion("HabitacionPrincipal", {"Velador Izq", "Xiaomi", true, 10});
    escenaNoche->agregar_Instruccion("HabitacionPrincipal", {"Velador Der", "Xiaomi", false, 0});
    escenaNoche->agregar_Instruccion("HabitacionPrincipal", {"Termostato Habitacion", "Carrier", true, 21});

    // Habitacion Chicos: todo apagado, termo a 22
    escenaNoche->agregar_Instruccion("HabitacionChicos", {"Luz RGB Techo", "Xiaomi", false, 0});
    escenaNoche->agregar_Instruccion("HabitacionChicos", {"Velador", "Philips", false, 0});
    escenaNoche->agregar_Instruccion("HabitacionChicos", {"Termostato Chicos", "LG", true, 22});

    // Exterior: alarmas prendidas, luces apagadas
    escenaNoche->agregar_Instruccion("Patio", {"Luz Patio", "Philips", false, 0});
    escenaNoche->agregar_Instruccion("Patio", {"Alarma Perimetral", "Ajax", true, 0});
    escenaNoche->agregar_Instruccion("Pileta", {"Luz Pileta", "Xiaomi", false, 0});
    escenaNoche->agregar_Instruccion("Pileta", {"Termostato Agua", "Peisa", false, 0});

    // Garage: alarmas ON
    escenaNoche->agregar_Instruccion("Garage", {"Luz Garage", "Philips", false, 0});
    escenaNoche->agregar_Instruccion("Garage", {"Alarma Movimiento", "Ring", true, 0});

    hub->agregar_escena(escenaNoche);

    cout << "--- Estado ANTES de la escena Noche ---" << endl;
    hub->printState();

    cout << endl << ">>> Ejecutando escena 'Noche'..." << endl << endl;
    hub->ejecutar_escena("Noche");

    cout << endl << "--- Estado DESPUES de la escena Noche ---" << endl;
    hub->printState();

    // ========================================================================
    // 17. ESCENA "Salir a trabajar" — todo apagado, alarmas ON
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   ESCENA: 'Salir a trabajar'" << endl;
    cout << "============================================================" << endl;

    auto escenaSalir = make_shared<Escena>("Salir a trabajar");

    // Apagar absolutamente todo y prender alarmas
    escenaSalir->agregar_Instruccion("Cocina", {"Luz Principal", "Philips", false, 0});
    escenaSalir->agregar_Instruccion("Cocina", {"Luz Mesada", "Xiaomi", false, 0});
    escenaSalir->agregar_Instruccion("Cocina", {"Termostato Cocina", "LG", false, 0});

    escenaSalir->agregar_Instruccion("Living", {"Luz Principal", "Samsung", false, 0});
    escenaSalir->agregar_Instruccion("Living", {"Luz RGB Techo", "Philips", false, 0});
    escenaSalir->agregar_Instruccion("Living", {"Termostato Living", "Carrier", false, 0});
    escenaSalir->agregar_Instruccion("Living", {"Alarma Humo", "Honeywell", true, 0});

    escenaSalir->agregar_Instruccion("BanoPB", {"Luz Espejo", "Osram", false, 0});
    escenaSalir->agregar_Instruccion("BanoPB", {"Termostato Piso", "LG", false, 0});

    escenaSalir->agregar_Instruccion("Garage", {"Luz Garage", "Philips", false, 0});
    escenaSalir->agregar_Instruccion("Garage", {"Alarma Movimiento", "Ring", true, 0});

    escenaSalir->agregar_Instruccion("HabitacionPrincipal", {"Luz Principal", "Philips", false, 0});
    escenaSalir->agregar_Instruccion("HabitacionPrincipal", {"Velador Izq", "Xiaomi", false, 0});
    escenaSalir->agregar_Instruccion("HabitacionPrincipal", {"Velador Der", "Xiaomi", false, 0});
    escenaSalir->agregar_Instruccion("HabitacionPrincipal", {"Termostato Habitacion", "Carrier", false, 0});
    escenaSalir->agregar_Instruccion("HabitacionPrincipal", {"Alarma Movimiento", "Ring", true, 0});

    escenaSalir->agregar_Instruccion("BanoSuite", {"Luz Espejo", "Osram", false, 0});
    escenaSalir->agregar_Instruccion("BanoSuite", {"Luz Ducha", "Xiaomi", false, 0});

    escenaSalir->agregar_Instruccion("HabitacionChicos", {"Luz RGB Techo", "Xiaomi", false, 0});
    escenaSalir->agregar_Instruccion("HabitacionChicos", {"Velador", "Philips", false, 0});
    escenaSalir->agregar_Instruccion("HabitacionChicos", {"Termostato Chicos", "LG", false, 0});

    escenaSalir->agregar_Instruccion("Patio", {"Luz Patio", "Philips", false, 0});
    escenaSalir->agregar_Instruccion("Patio", {"Alarma Perimetral", "Ajax", true, 0});
    escenaSalir->agregar_Instruccion("Pileta", {"Luz Pileta", "Xiaomi", false, 0});
    escenaSalir->agregar_Instruccion("Pileta", {"Termostato Agua", "Peisa", false, 0});

    hub->agregar_escena(escenaSalir);

    cout << ">>> Ejecutando escena 'Salir a trabajar'..." << endl << endl;
    hub->ejecutar_escena("Salir a trabajar");

    cout << endl << "--- Estado FINAL despues de Salir a trabajar ---" << endl;
    hub->printState();

    // ========================================================================
    // 18. INTENTAR EJECUTAR ESCENA QUE NO EXISTE
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   TEST: Ejecutar escena inexistente" << endl;
    cout << "============================================================" << endl;
    hub->ejecutar_escena("Fiesta");

    // ========================================================================
    // 19. INTENTAR AGREGAR ESCENA DUPLICADA
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   TEST: Agregar escena duplicada" << endl;
    cout << "============================================================" << endl;
    auto escenaExtra = make_shared<Escena>("Extra");
    hub->agregar_escena(escenaExtra);
    hub->agregar_escena(escenaExtra);  // Deberia dar error

    // ========================================================================
    // 20. DESACTIVAR TODA LA CASA (recursivo desde Root)
    // ========================================================================
    cout << endl << "============================================================" << endl;
    cout << "   TEST: deactivate() en Casa (apagar TODO recursivamente)" << endl;
    cout << "============================================================" << endl;
    casa->deactivate();

    cout << endl << "--- Estado final: toda la casa apagada ---" << endl;
    hub->printState();

    cout << endl << "============================================================" << endl;
    cout << "   FIN DE TODOS LOS TESTS" << endl;
    cout << "============================================================" << endl;

    return 0;
}
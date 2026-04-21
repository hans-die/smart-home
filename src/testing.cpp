#include "../include/devices.h"
#include "../include/dominio.h"
#include "../include/factory.h"
#include "../include/escena.h"
#include "../include/ControlHub.h"
#include <iostream>
using namespace std;

/*
 *  ESTRUCTURA JERÁRQUICA (4 niveles de profundidad):
 *
 *  Casa                                    [nivel 1]
 *  ├── PlantaBaja                          [nivel 2]
 *  │   ├── Living                          [nivel 3]
 *  │   │   └── BanoLiving                  [nivel 4]
 *  │   └── Cocina                          [nivel 3]
 *  ├── PrimerPiso                          [nivel 2]
 *  │   ├── Habitacion                      [nivel 3]
 *  │   └── BanoSuite                       [nivel 3]
 *  └── Exterior                            [nivel 2]
 *      └── Patio                           [nivel 3]
 *
 *  10 dominios totales, 15 dispositivos cubriendo los 7 tipos.
 *  Nombres repetidos en distintos dominios: "Luz Espejo" y "TV".
 *
 *  NOTA: No hay memory leaks porque toda la jerarquía usa std::shared_ptr.
 *  Al salir de main(), los shared_ptr se destruyen en cadena y liberan
 *  todos los recursos automáticamente (no hay ciclos en el árbol).
 */

int main() {
    cout << "============================================================" << endl;
    cout << "   SISTEMA DE CASA INTELIGENTE - DEMO DE ENTREGA           " << endl;
    cout << "============================================================" << endl;

    // 1. CREACIÓN DE DISPOSITIVOS CON LA FACTORY UNIFICADA
    cout << "\n>>> [1] Creando dispositivos con DeviceFactory::create" << endl;

    // --- Living (3 dispositivos) ---
    auto luzPrincipalLiving = DeviceFactory::create({DeviceType::Lampara,        "Luz Principal",     "Philips",    80});
    auto tvLiving           = DeviceFactory::create({DeviceType::TV,             "TV",                "Samsung",    5});
    auto parlanteLiving     = DeviceFactory::create({DeviceType::Parlante,       "Parlante Sonos",    "Sonos",      40});

    // --- BanoLiving (2 dispositivos) ---
    auto luzEspejoBanoLiv   = DeviceFactory::create({DeviceType::Lampara,        "Luz Espejo",        "Osram",      50});
    auto luzAmbiente        = DeviceFactory::create({DeviceType::MultiColorLamp, "Luz Ambiente",      "Xiaomi",     128});

    // --- Cocina (2 dispositivos) ---
    auto alarmaHumo         = DeviceFactory::create({DeviceType::Alarma,         "Alarma Humo",       "Honeywell",  0});
    auto termoCocina        = DeviceFactory::create({DeviceType::Termostato,     "Termostato Cocina", "LG",         22});

    // --- Habitacion (3 dispositivos) ---
    auto veladorHab         = DeviceFactory::create({DeviceType::QuadColorLamp,  "Velador",           "Philips",    2});
    auto tvHabitacion       = DeviceFactory::create({DeviceType::TV,             "TV",                "LG",         10});  // mismo nombre que Living
    auto termoHab           = DeviceFactory::create({DeviceType::Termostato,     "Termostato Habitacion", "Carrier", 21});

    // --- BanoSuite (2 dispositivos) ---
    auto luzEspejoSuite     = DeviceFactory::create({DeviceType::Lampara,        "Luz Espejo",        "Osram",      60});  // mismo nombre que BanoLiving
    auto luzDucha           = DeviceFactory::create({DeviceType::MultiColorLamp, "Luz Ducha",         "Xiaomi",     255});

    // --- Patio (3 dispositivos) ---
    auto luzPatio           = DeviceFactory::create({DeviceType::QuadColorLamp,  "Luz Patio",         "Philips",    1});
    auto alarmaPerimetral   = DeviceFactory::create({DeviceType::Alarma,         "Alarma Perimetral", "Ajax",       0});
    auto parlanteExterior   = DeviceFactory::create({DeviceType::Parlante,       "Parlante Exterior", "JBL",        30});

    cout << "15 dispositivos creados (3 Lamparas, 2 MultiColor, 2 QuadColor, 2 Termostatos, 2 Alarmas, 2 TVs, 2 Parlantes)." << endl;

    // 2. CREACIÓN DE DOMINIOS
    cout << "\n>>> [2] Creando dominios" << endl;

    auto casa         = make_shared<Dominio>("Casa");
    auto plantaBaja   = make_shared<Dominio>("PlantaBaja");
    auto primerPiso   = make_shared<Dominio>("PrimerPiso");
    auto exterior     = make_shared<Dominio>("Exterior");
    auto living       = make_shared<Dominio>("Living");
    auto banoLiving   = make_shared<Dominio>("BanoLiving");
    auto cocina       = make_shared<Dominio>("Cocina");
    auto habitacion   = make_shared<Dominio>("Habitacion");
    auto banoSuite    = make_shared<Dominio>("BanoSuite");
    auto patio        = make_shared<Dominio>("Patio");

    cout << "10 dominios creados." << endl;

    // ========================================================================
    // 3. CONSTRUCCIÓN DEL ÁRBOL (Patrón Composite vía Dominio::add)
    // ========================================================================
    cout << "\n>>> [3] Armando jerarquía de dominios y dispositivos" << endl;

    // Dispositivos en sus dominios hoja
    living->add(luzPrincipalLiving);
    living->add(tvLiving);
    living->add(parlanteLiving);

    banoLiving->add(luzEspejoBanoLiv);
    banoLiving->add(luzAmbiente);

    cocina->add(alarmaHumo);
    cocina->add(termoCocina);

    habitacion->add(veladorHab);
    habitacion->add(tvHabitacion);
    habitacion->add(termoHab);

    banoSuite->add(luzEspejoSuite);
    banoSuite->add(luzDucha);

    patio->add(luzPatio);
    patio->add(alarmaPerimetral);
    patio->add(parlanteExterior);

    // Dominios contenidos en otros dominios (árbol de 4 niveles)
    living->add(banoLiving);        // nivel 4: BanoLiving cuelga de Living
    plantaBaja->add(living);
    plantaBaja->add(cocina);
    primerPiso->add(habitacion);
    primerPiso->add(banoSuite);
    exterior->add(patio);
    casa->add(plantaBaja);
    casa->add(primerPiso);
    casa->add(exterior);

    // 4. CENTRAL HUB — setRoot + registro de componentes
    cout << "\n>>> [4] Creando ControlHub y registrando la casa" << endl;

    auto hub = make_shared<ControlHub>();
    hub->setRoot(casa);

    // Registrar dominios
    hub->registrar(casa);
    hub->registrar(plantaBaja);
    hub->registrar(primerPiso);
    hub->registrar(exterior);
    hub->registrar(living);
    hub->registrar(banoLiving);
    hub->registrar(cocina);
    hub->registrar(habitacion);
    hub->registrar(banoSuite);
    hub->registrar(patio);

    // Registrar dispositivos (segundo argumento = dominio contenedor)
    hub->registrar(luzPrincipalLiving, "Living");
    hub->registrar(tvLiving,           "Living");
    hub->registrar(parlanteLiving,     "Living");
    hub->registrar(luzEspejoBanoLiv,   "BanoLiving");
    hub->registrar(luzAmbiente,        "BanoLiving");
    hub->registrar(alarmaHumo,         "Cocina");
    hub->registrar(termoCocina,        "Cocina");
    hub->registrar(veladorHab,         "Habitacion");
    hub->registrar(tvHabitacion,       "Habitacion");          // "TV" repetido OK: distinto dominio
    hub->registrar(termoHab,           "Habitacion");
    hub->registrar(luzEspejoSuite,     "BanoSuite");           // "Luz Espejo" repetido OK: distinto dominio
    hub->registrar(luzDucha,           "BanoSuite");
    hub->registrar(luzPatio,           "Patio");
    hub->registrar(alarmaPerimetral,   "Patio");
    hub->registrar(parlanteExterior,   "Patio");

    // 5. ESTADO INICIAL
    cout << "\n============================================================" << endl;
    cout << "   ESTADO INICIAL DE LA CASA" << endl;
    cout << "============================================================" << endl;
    hub->printState();

    // 6. ESCENA 1: "Noche" — apagar luces comunes, bajar termostatos,
    //    dejar veladores tenues, activar alarma perimetral
    cout << "\n============================================================" << endl;
    cout << "   ESCENA 1: 'Noche'" << endl;
    cout << "============================================================" << endl;

    auto escenaNoche = make_shared<Escena>("Noche");

    escenaNoche->agregar_Instruccion("Living",      {"Luz Principal",     "Philips",   false, 0});
    escenaNoche->agregar_Instruccion("Living",      {"TV",                "Samsung",   false, 5});
    escenaNoche->agregar_Instruccion("Living",      {"Parlante Sonos",    "Sonos",     false, 0});
    escenaNoche->agregar_Instruccion("BanoLiving",  {"Luz Espejo",        "Osram",     false, 0});
    escenaNoche->agregar_Instruccion("BanoLiving",  {"Luz Ambiente",      "Xiaomi",    true,  32});   // luz tenue
    escenaNoche->agregar_Instruccion("Cocina",      {"Termostato Cocina", "LG",        true,  19});
    escenaNoche->agregar_Instruccion("Habitacion",  {"Velador",           "Philips",   true,  1});    // blanco tenue
    escenaNoche->agregar_Instruccion("Habitacion",  {"TV",                "LG",        false, 10});
    escenaNoche->agregar_Instruccion("Habitacion",  {"Termostato Habitacion", "Carrier", true, 21});
    escenaNoche->agregar_Instruccion("Patio",       {"Alarma Perimetral", "Ajax",      true,  0});
    escenaNoche->agregar_Instruccion("Patio",       {"Luz Patio",         "Philips",   false, 1});

    hub->agregar_escena(escenaNoche);

    cout << "\n>>> Ejecutando escena 'Noche'..." << endl;
    hub->ejecutar_escena("Noche");

    cout << "\n--- Estado DESPUES de 'Noche' ---" << endl;
    hub->printState();

    // 7. ESCENA 2: "Salir" — apagar todo, activar ambas alarmas
    cout << "\n============================================================" << endl;
    cout << "   ESCENA 2: 'Salir'" << endl;
    cout << "============================================================" << endl;

    auto escenaSalir = make_shared<Escena>("Salir");

    escenaSalir->agregar_Instruccion("Living",      {"Luz Principal",     "Philips",   false, 0});
    escenaSalir->agregar_Instruccion("Living",      {"TV",                "Samsung",   false, 5});
    escenaSalir->agregar_Instruccion("Living",      {"Parlante Sonos",    "Sonos",     false, 0});
    escenaSalir->agregar_Instruccion("BanoLiving",  {"Luz Espejo",        "Osram",     false, 0});
    escenaSalir->agregar_Instruccion("BanoLiving",  {"Luz Ambiente",      "Xiaomi",    false, 0});
    escenaSalir->agregar_Instruccion("Cocina",      {"Alarma Humo",       "Honeywell", true,  0});
    escenaSalir->agregar_Instruccion("Cocina",      {"Termostato Cocina", "LG",        false, 22});
    escenaSalir->agregar_Instruccion("Habitacion",  {"Velador",           "Philips",   false, 1});
    escenaSalir->agregar_Instruccion("Habitacion",  {"TV",                "LG",        false, 10});
    escenaSalir->agregar_Instruccion("Habitacion",  {"Termostato Habitacion", "Carrier", false, 21});
    escenaSalir->agregar_Instruccion("BanoSuite",   {"Luz Espejo",        "Osram",     false, 0});
    escenaSalir->agregar_Instruccion("BanoSuite",   {"Luz Ducha",         "Xiaomi",    false, 0});
    escenaSalir->agregar_Instruccion("Patio",       {"Luz Patio",         "Philips",   false, 1});
    escenaSalir->agregar_Instruccion("Patio",       {"Alarma Perimetral", "Ajax",      true,  0});
    escenaSalir->agregar_Instruccion("Patio",       {"Parlante Exterior", "JBL",       false, 0});

    hub->agregar_escena(escenaSalir);

    cout << "\n>>> Ejecutando escena 'Salir'..." << endl;
    hub->ejecutar_escena("Salir");

    cout << "\n--- Estado FINAL (despues de 'Salir') ---" << endl;
    hub->printState();

    cout << "\n============================================================" << endl;
    cout << "   FIN DE LA DEMO" << endl;
    cout << "============================================================" << endl;

    return 0;
}
#include "include/devices.h"
#include "include/dominio.h"
#include "include/factory.h"
#include "include/escena.h"
#include "include/ControlHub.h"

int main() {
    // 1. Crear dispositivos con la factory
    DeviceData luzData = {1, "Luz Cocina", "Philips", 100};
    DeviceData alarmaData = {3, "Alarma Frente", "Samsung", 0};
    DeviceData termoData = {2, "Termostato Living", "LG", 22};

    LampFactory lampFactory;
    AlarmFactory alarmFactory;
    ThermoFactory thermoFactory;

    auto luz = shared_ptr<Dispositivo>(lampFactory.createDevice(luzData));
    auto alarma = shared_ptr<Dispositivo>(alarmFactory.createDevice(alarmaData));
    auto termo = shared_ptr<Dispositivo>(thermoFactory.createDevice(termoData));

    // 2. Crear dominios
    auto casa = make_shared<Dominio>("Casa");
    auto cocina = make_shared<Dominio>("Cocina");
    auto patio = make_shared<Dominio>("Patio");

    // 3. Construir árbol
    cocina->add(luz);
    cocina->add(termo);
    patio->add(alarma);
    casa->add(cocina);
    casa->add(patio);

    // 4. Hub
    auto hub = make_shared<CentralHub>();
    hub->setRoot(casa);

    // 5. Imprimir estado inicial
    cout << "=== Estado inicial ===" << endl;
    hub->printState();

    // 6. Crear y ejecutar escena
    auto escena = make_shared<Escena>("Noche");
    State luzState = {"Luz Cocina", "Philips", true, 50};
    State alarmaState = {"Alarma Frente", "Samsung", true, 0};
    escena->agregar_Instruccion("Cocina", luzState);
    escena->agregar_Instruccion("Patio", alarmaState);
    hub->agregar_escena(escena);
    hub->ejecutar_escena("Noche");

    // 7. Imprimir estado final
    cout << "=== Estado final ===" << endl;
    hub->printState();

    return 0;
}
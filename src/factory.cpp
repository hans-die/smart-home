#include "../include/factory.h"

// Instancia la factory necesaria, segun haga falta para cada dipsositivo
shared_ptr<Dispositivo> DeviceFactory::create(const DeviceData& info) {
    switch (info.type) {
        case DeviceType::Lampara:
        case DeviceType::MultiColorLamp:
        case DeviceType::QuadColorLamp: {
            LampFactory f;
            return f.createDevice(info); 
        }
        case DeviceType::Termostato: {
            ThermoFactory f;
            return f.createDevice(info);
        }
        case DeviceType::Alarma: {
            AlarmFactory f;
            return f.createDevice(info);
        }
        case DeviceType::TV: {
            TVFactory f;
            return f.createDevice(info);
        }
        case DeviceType::Parlante: {
            ParlanteFactory f;
            return f.createDevice(info);
        }
    }
    return nullptr;
}

// Una factory para los 3 tipos de lamparas, mas ordenado
shared_ptr<Dispositivo> LampFactory::createDevice(const DeviceData& info) {
    if (info.type == DeviceType::MultiColorLamp)
        return make_shared<MultiColorLamp>(info.name, info.brand, info.value);
    if (info.type == DeviceType::QuadColorLamp)
        return make_shared<QuadColorLamp>(info.name, info.brand, info.value);
    return make_shared<Lampara>(info.name, info.brand, info.value);
}

shared_ptr<Dispositivo> ThermoFactory::createDevice(const DeviceData& info) {
    return make_shared<Termostato>(info.name, info.brand, info.value);
}

shared_ptr<Dispositivo> AlarmFactory::createDevice(const DeviceData& info) {
    return make_shared<Alarma>(info.name, info.brand, 0); // El valor de alarma es propio del programa
}

shared_ptr<Dispositivo> TVFactory::createDevice(const DeviceData& info) {
    return make_shared<TV>(info.name, info.brand, info.value);
}

shared_ptr<Dispositivo> ParlanteFactory::createDevice(const DeviceData& info) {
    return make_shared<Parlante>(info.name, info.brand, info.value);
}
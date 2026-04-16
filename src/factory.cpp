#include "../include/factory.h"
Dispositivo* LampFactory::createDevice(const DeviceData& info) {
            if (info.type == 1.1) {
                return new MultiColorLamp(info.name, info.brand, info.value);
            } else if (info.type == 1.2) {
                return new QuadColorLamp(info.name, info.brand, info.value);
            }
            return new Lampara(info.name, info.brand, info.value);
        }

Dispositivo* ThermoFactory::createDevice(const DeviceData& info) {
                return new Termostato(info.name, info.brand, info.value);
            }

Dispositivo* AlarmFactory::createDevice(const DeviceData& info) {
                return new Alarma(info.name, info.brand, info.value);
            }

Dispositivo* TVFactory::createDevice(const DeviceData& info) {
        return new TV(info.name, info.brand, info.value);
}

Dispositivo* ParlanteFactory::createDevice(const DeviceData& info) {
    return new Parlante(info.name, info.brand, info.value);
}

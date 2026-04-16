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

/*
El main y la eleccion de tipos funciona de la siguiente forma:
Catalalogo
1. Lampara Regular
    1.1 Lampara Multicolor
    1.2 Lampara Que falta programar
2. Termostato
3. Radio

Basicamente el usuario escribe el tipo que quiere segun el catalogo (1, 1.1, 3, etc), y cada factory guarda su tipo
(1 Lampara, 2 termostato, etc) => si la parte entera coincide (pues a la factory no le importa que lampara especifca)
es, se llama a la correspondite. Asi queda entonces implementada la Factory para crear dispositivos/
Pseudo: 
double eleccionUsuario; 

for (auto f : listaFabricas) {
    /// Si la parte entera de la fabrica coincide con la parte entera de la eleccion
    if (f->getTipo() == int(eleccionUsuario)) {
        Dispositivo* d = f->crear(eleccionUsuario, "Nombre", "Marca", 0);
        misDispositivos.push_back(d);
        break; 
    }
}

*/
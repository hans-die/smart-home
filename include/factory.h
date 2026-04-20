#pragma once
#include "devices.h"
#include <memory>

enum class DeviceType {
    Lampara,
    MultiColorLamp,
    QuadColorLamp,
    Termostato,
    Alarma,
    TV,
    Parlante
};

struct DeviceData {
    DeviceType type;
    string name;
    string brand;
    int value;
};

class DeviceFactory {
    public:
        virtual ~DeviceFactory() {}
        virtual shared_ptr<Dispositivo> createDevice(const DeviceData& info) = 0;
        // Instancia universal para crear, la funcion DeviceFactory::create(...) éste despacha internamente.
        // a las factories que correspondan
        static shared_ptr<Dispositivo> create(const DeviceData& info);
};

class LampFactory : public DeviceFactory {
    public:
        shared_ptr<Dispositivo> createDevice(const DeviceData& info) override;
};

class ThermoFactory : public DeviceFactory {
    public:
        shared_ptr<Dispositivo> createDevice(const DeviceData& info) override;
};

class AlarmFactory : public DeviceFactory {
    public:
        shared_ptr<Dispositivo> createDevice(const DeviceData& info) override;
};

class TVFactory : public DeviceFactory {
    public:
        shared_ptr<Dispositivo> createDevice(const DeviceData& info) override;
};

class ParlanteFactory : public DeviceFactory {
    public:
        shared_ptr<Dispositivo> createDevice(const DeviceData& info) override;
};
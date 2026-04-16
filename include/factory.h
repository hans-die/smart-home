#pragma once
#include "devices.h"

struct DeviceData {
    double type;
    string name;
    string brand;
    int value;
};


class DeviceFactory {
    protected:
        int type = 0;
    public:
        DeviceFactory(int typef) : type(typef) {};
        virtual Dispositivo* createDevice(const DeviceData& info) = 0;
        virtual ~DeviceFactory() {}
        virtual int getType() {
            return type;
        };
};

class LampFactory : public DeviceFactory {
    public:
        LampFactory() : DeviceFactory(1) {};
        Dispositivo* createDevice(const DeviceData& info) override;
};

class ThermoFactory : public DeviceFactory {
    public:
        ThermoFactory() : DeviceFactory(2) {};
        Dispositivo* createDevice(const DeviceData& info) override;
};

class AlarmFactory : public DeviceFactory {
    public:
        AlarmFactory() : DeviceFactory(3) {};
        Dispositivo* createDevice(const DeviceData& info) override;
};

class TVFactory : public DeviceFactory {
    public: 
        TVFactory() : DeviceFactory(4) {};
        Dispositivo* createDevice(const DeviceData& info) override;
};

class ParlanteFactory : public DeviceFactory {
    public:
        ParlanteFactory() : DeviceFactory(5) {};
        Dispositivo* createDevice(const DeviceData& info) override;
};
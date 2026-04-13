#include "devices.cpp"

using DeviceData = struct {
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
        Dispositivo* createDevice(const DeviceData& info);
};

class ThermoFactory : public DeviceFactory {
    public:
        ThermoFactory() : DeviceFactory(2) {};
        Dispositivo* createDevice(const DeviceData& info) override {
                return new Termostato(info.name, info.brand, info.value);
        }
};

class AlarmFactory : public DeviceFactory {
    public:
        AlarmFactory() : DeviceFactory(3) {};
        Dispositivo* createDevice(const DeviceData& info) override {};
};

#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <array>
#include <memory>
using namespace std;

// Struct para devolver el Estado de un Dispositvo
struct State {
    string name;
    string brand;
    bool active;
    int value;
};

class IComponent {
    public:
        virtual void activate() = 0;
        virtual void deactivate() = 0; 
        virtual string getName() = 0; 
        virtual void show(int indent) = 0;
        virtual ~IComponent() {}

};

class Dispositivo : public IComponent {
    protected: 
        string name;
        string brand;
        bool active;
        int value;
    public: 
        Dispositivo(const string& nameu, const string& brandu, int valueu) : name(nameu), brand(brandu), active(false), value(valueu) {};
        virtual void deactivate() override;
        virtual State getState(); 
        string getName() override;
        void setBrand(const string& brandu);
        void setName(const string& nameu);
        virtual void setValue(int valueu);
        virtual void show(int indent) override;
        

};

class Alarma : public Dispositivo {
    public:
        // El value no es puesto por el usuario para alarma
            // Nosotros incializamos en factory con 0, si en una futura implementacion este valor toma un sentido
            // para el usuario basta con cambiarlo en ese archivo (asi se separa al objeto de su creacion)
        Alarma(const string& nameu, const string& brandu, int valueu=0) : Dispositivo(nameu, brandu, valueu) {};
        void activate() override;
        void setValue(int valueu) override;
};

class Termostato : public Dispositivo {
    public:
        Termostato(const string& nameu, const string& brandu, int valueu) : Dispositivo(nameu, brandu, valueu) {
            if (valueu < 0 || valueu > 100) { 
                cout << "Temperatura invalida (valida 0-100), se fijara en 24" << endl;
                value = 24;
            } 
        };
        void activate() override;
        void setValue(int valueu) override;
};

class TV : public Dispositivo {
    public: 
        TV(const string& nameu, const string& brandu, int valueu) : Dispositivo(nameu, brandu, valueu) {
            if (valueu <= 0 || valueu > 1000) { 
                cout << "Canal invalido, validos de 1-1000" << endl; 
                value = 1;
            }
        };
        void activate() override;
        void setValue(int valueu) override;
};

class Parlante : public Dispositivo {
    public:
        Parlante(const string& nameu, const string& brandu, int valueu) : Dispositivo(nameu, brandu, valueu) {
            if (valueu < 0 || valueu > 100) { 
                cout << "Volumen invalido, validos de 0-100" << endl; 
                value = 0;
            }
        }; 
        void activate() override;
        void setValue(int valueu) override;
};

class Lampara : public Dispositivo {
    public:
        Lampara(const string& nameu, const string& brandu, int valueu) : Dispositivo(nameu, brandu, valueu) {};
        void activate() override;
};

class MultiColorLamp : public Lampara {
    public:
        MultiColorLamp(const string& nameu, const string& brandu, int valueu) : Lampara(nameu, brandu, valueu) {};
        void activate() override;
};

class QuadColorLamp : public Lampara {
    protected: 
        array<string, 4> colors = {"White", "Blue", "Red", "Green"};
    public: 
        QuadColorLamp(const string& nameu, const string& brandu, int valueu) : Lampara(nameu, brandu, valueu) {
            if (valueu > 4 || valueu < 1) {
                value = 1; // se reincia
                cout << "Valor invalido (solo se permite de 1-4), se reincia a 1" << endl;
                cout << "White (1), Blue (2), Red (3), Green (4)." << endl;
            }
        };
        void activate() override;
        void setValue(int valueu) override;
};





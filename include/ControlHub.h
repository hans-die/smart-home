#pragma once
#include "escena.h"
#include "devices.h"
#include "dominio.h"
#include <iostream>
#include <vector>
#include <memory>
using namespace std;

class CentralHub {
    private:
        vector<shared_ptr<Escena>> scenes;
        shared_ptr<Dominio> Root;
    public:
        void setRoot(shared_ptr<Dominio> Rootu);
        void agregar_escena(shared_ptr<Escena> scene);
        void ejecutar_escena(const string& name);
        void printState();
        /*
        void registrar(shared_ptr<IComponent> object) {
            Dominio * domain = dynamic_cast<Dominio*>(object);
            if (domain) {
                domains.push_back(domain);
                return
            }
            Dispositivo * device = dynamic_cast<Dispositivo*>(object);
            if (device) {
                devices.push_back()
            }
        }
        */
};


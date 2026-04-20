#pragma once
#include "escena.h"
#include "devices.h"
#include "dominio.h"
#include <iostream>
#include <vector>
#include <memory>
#include <map>
using namespace std;


class CentralHub {
    private:
        vector<shared_ptr<Escena>> scenes;
        vector<shared_ptr<Dominio>> domains;   
        // clave: nombre del dominio. valor: dispositivos registrados en ese dominio.
        map<string, vector<shared_ptr<Dispositivo>>> devices;  
        shared_ptr<Dominio> Root;
    public:
        void setRoot(shared_ptr<Dominio> Rootu);
        void registrar(shared_ptr<IComponent> object, const string& domainName = "");
        void agregar_escena(shared_ptr<Escena> scene);
        void ejecutar_escena(const string& name);
        void printState();
};


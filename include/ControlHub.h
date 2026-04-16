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
        map<string, vector<shared_ptr<IComponent>>> devices;
        vector<shared_ptr<IComponent>> domains;
        shared_ptr<Dominio> Root;
    public:
        void setRoot(shared_ptr<Dominio> Rootu);
        void registrar(shared_ptr<IComponent> object, string name); // El string es en que dominio se quiere agregar
        //! Verificar esta (se elimina)
        void borrar_escena(const string& name); // -> para borrar escenas
        //! 
        
        void agregar_escena(shared_ptr<Escena> scene);
        void ejecutar_escena(const string& name);
        void printState();
};


#pragma once
#include "devices.h"
#include "dominio.h"
#include <map>
#include <memory>

class Escena {
    private:
        string name;
        map<string, vector<State>> scene;
    public:
        Escena(const string& nameu) : name(nameu) {};
        string getName();
        void agregar_Instruccion(const string& domain, State device);
        void ejecutar(shared_ptr<IComponent> componente);

};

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

        //! NUEVO
        //! Falta implementar estas (son faciles) y enlazarlas con el main
        void registrar(shared_ptr<IComponent> object, string name); // El string es en que dominio se quiere agregar
        // void borrar(shared_ptr<IComponent> object, string name); // -> para borrar dominios enteros, o dispositivos
        // void editar_dispositivo(string name, State new_state, string domain) // -> para editar dispositivo puntual
        // void activar_dispositivo(string name, string domain) 
        // void desactivar_dispositivo(string name, string domain)
        // void activar_todos_por_dominio(string domain) ->
        // void desactivar_todos_por_dominio(string domain)
        // void listar_dominios()
        // void listar_dipositivos_por_dominio() -> para visualizacion y main

        //! Verificar esta
        void borrar_escena(const string& name); // -> para borrar escenas
        // void agregar_instruccion_escena(const string& scene, const string& device, State new_state)


        //! Termina lo nuevo

        void agregar_escena(shared_ptr<Escena> scene);
        void ejecutar_escena(const string& name);
        void printState();
};


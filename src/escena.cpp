#include "../include/escena.h"

string Escena::getName() {
    return name;
}

void Escena::agregar_Instruccion(const string& domain, State device) {
            if (scene.count(domain)) {
                for (auto &curr : scene[domain]) {
                    if (device.name == curr.name) { // Si ya esta este dispositivo, se reemplaza
                        curr = device;
                        return;
                    }
                }
                scene[domain].push_back(device); // Si no estaba, pero ya habia elems, se agrega al final
                return;
            }
            scene[domain] = {device}; // Si es nuevo dominio, se inicializa el vector con este único elemento
        };

void Escena::ejecutar(shared_ptr<IComponent> componente) { // En la 1era iteracion se pasa la casa
            // 1. Intentamos ver si el componente actual es un Dominio 
            // Puede ser dispositivo por la recursion, si lo es se ignora
            auto dom = dynamic_cast<Dominio*>(componente.get());
            
            if (dom) {
                string nombreActual = dom->getName();

                // 2. Si este dominio tiene instrucciones en nuestra escena
                if (scene.count(nombreActual)) {
                    // Recorremos las instrucciones (States) guardadas para este dominio
                    for (const auto& instruccion : scene[nombreActual]) {
                        // Usamos editState de Dominio para que busque al dispositivo por nombre y lo actualice
                        dom->editState( 
                            instruccion.name, instruccion.value, 
                            instruccion.brand, instruccion.name, // No permite cambiar el nombre via Escena
                            instruccion.active
                        );
                    }
                }
                // 3. RECURSIÓN: Aplicar a todos los hijos del dominio
                // Puede haber sub-dominios que también tienen instrucciones en el map
                for (auto& hijo : dom->getBranch()) {
                    ejecutar(hijo); 
                        }
                    }
                }

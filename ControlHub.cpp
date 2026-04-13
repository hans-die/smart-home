#include "ControlHub.h"


void CentralHub::setRoot(shared_ptr<Dominio> Rootu) {
    Root = Rootu;
    }

void CentralHub::agregar_escena(shared_ptr<Escena> new_scene) {
    // Para vectores, hay que buscar manualmente si ya existe
    for (const auto& s : scenes) {
        if (s == new_scene) { // O comparar por nombre si preferís
            cout << "Escena ya existente" << endl;
                return;
            }
        }
        scenes.push_back(new_scene); // Los vectores usan push_back
    }

void CentralHub::ejecutar_escena(string name) {
    // Usamos un iterador para poder borrar de forma segura
    for (auto it = scenes.begin(); it != scenes.end(); ++it) {
        if ((*it)->getName() == name) { // Suponiendo que tenés un getName()
            (*it)->ejecutar(Root);
                    
            // Si realmente querés borrarla después de ejecutarla:
            scenes.erase(it); 
            return;
        }
    }
    cout << "Escena no existente" << endl;
}

void CentralHub::printState() {
    Root->show(0);
}


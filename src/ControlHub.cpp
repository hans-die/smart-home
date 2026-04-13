#include "../include/ControlHub.h"
#include <algorithm> // Necesario para algunas operaciones de búsqueda
using namespace std;

void CentralHub::setRoot(shared_ptr<Dominio> Rootu) {
    Root = Rootu;
}

void CentralHub::agregar_escena(shared_ptr<Escena> scene) {
    // En un vector, buscamos manualmente si el puntero ya existe
    for (const auto& s : scenes) {
        if (s == scene) {
            cout << "Error: La escena ya existe en el Hub." << endl;
            return;
        }
    }
    scenes.push_back(scene);
}

void CentralHub::ejecutar_escena(const string& name) {
    // Usamos un iterador para poder borrar el elemento mientras recorremos
    for (auto it = scenes.begin(); it != scenes.end(); ++it) {
        // Asumiendo que Escena tiene un método getName()
        if ((*it)->getName() == name) {
            (*it)->ejecutar(Root);
            
            // Borramos la escena del vector después de ejecutarla
            scenes.erase(it); 
            cout << "Escena '" << name << "' ejecutada y removida." << endl;
            return;
        }
    }
    cout << "Error: Escena '" << name << "' no encontrada." << endl;
}

void CentralHub::printState() {
    if (Root) {
        Root->show(0); // Asumiendo que Dominio tiene un método show
    } else {
        cout << "Root no definido." << endl;
    }
}
#include "../include/ControlHub.h"
#include <algorithm> // Necesario para algunas operaciones de búsqueda

void CentralHub::setRoot(std::shared_ptr<Dominio> Rootu) {
    Root = Rootu;
}

void CentralHub::agregar_escena(std::shared_ptr<Escena> scene) {
    // En un vector, buscamos manualmente si el puntero ya existe
    for (const auto& s : scenes) {
        if (s == scene) {
            std::cout << "Error: La escena ya existe en el Hub." << std::endl;
            return;
        }
    }
    scenes.push_back(scene);
}

void CentralHub::ejecutar_escena(std::string name) {
    // Usamos un iterador para poder borrar el elemento mientras recorremos
    for (auto it = scenes.begin(); it != scenes.end(); ++it) {
        // Asumiendo que Escena tiene un método getName()
        if ((*it)->getName() == name) {
            (*it)->ejecutar(Root);
            
            // Borramos la escena del vector después de ejecutarla
            scenes.erase(it); 
            std::cout << "Escena '" << name << "' ejecutada y removida." << std::endl;
            return;
        }
    }
    std::cout << "Error: Escena '" << name << "' no encontrada." << std::endl;
}

void CentralHub::printState() {
    if (Root) {
        Root->show(0); // Asumiendo que Dominio tiene un método show
    } else {
        std::cout << "Root no definido." << std::endl;
    }
}
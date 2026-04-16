#include "../include/ControlHub.h"
#include <algorithm> // Necesario para algunas operaciones de búsqueda
using namespace std;

void CentralHub::setRoot(shared_ptr<Dominio> Rootu) {
    Root = Rootu;
}

void CentralHub::registrar(shared_ptr<IComponent> object, string name) {
    if (!object) {
        cout << "Error: objeto nulo, no se puede registrar." << endl;
        return;
    }

    // Caso 1: es un Dominio
    auto dom = dynamic_pointer_cast<Dominio>(object);
    if (dom) {
        // Verificar nombre unico entre TODOS los dominios existentes
        for (auto& d : domains) {
            if (d->getName() == dom->getName()) {
                cout << "Error: ya existe un dominio con el nombre '" 
                     << dom->getName() << "'." << endl;
                return;
            }
        }

        // Si no se especifica padre, se agrega a la raiz, si no exsiste raiz, se retorna error.
        if (name.empty()) {
            if (!Root) {
                cout << "Error: no existe dominio raiz. Use setRoot() primero." << endl;
                return;
            }
            Root->add(dom);
            domains.push_back(dom);
            cout << "Dominio '" << dom->getName() 
                 << "' registrado bajo la raiz '" << Root->getName() << "'." << endl;
            return;
        }

        // Buscar el dominio padre
        shared_ptr<Dominio> padre = nullptr;
        for (auto& d : domains) {
            if (d->getName() == name) {
                padre = dynamic_pointer_cast<Dominio>(d);
                break;
            }
        }
        if (!padre) {
            cout << "Error: el dominio padre '" << name << "' no existe." << endl;
            return;
        }

        // Agregarlo como hijo del padre y registrarlo en la lista global
        padre->add(dom);
        domains.push_back(dom);
        cout << "Dominio '" << dom->getName() 
             << "' registrado dentro de '" << name << "'." << endl;
        return;
    }

    // Caso 2: es un Dispositivo
    auto dev = dynamic_pointer_cast<Dispositivo>(object);
    if (dev) {
        // Verificar que el dominio destino exista
        bool dominioExiste = false;
        for (auto& d : domains) {
            if (d->getName() == name) {
                dominioExiste = true;
                break;
            }
        }
        if (!dominioExiste) {
            cout << "Error: el dominio '" << name << "' no existe." << endl;
            return;
        }

        // Verificar nombre unico dentro del dominio
        auto& lista = devices[name];
        for (auto& existente : lista) {
            if (existente->getName() == dev->getName()) {
                cout << "Error: ya existe un dispositivo con el nombre '" 
                     << dev->getName() << "' en el dominio '" << name << "'." << endl;
                return;
            }
        }
        lista.push_back(dev);
        cout << "Dispositivo '" << dev->getName() 
             << "' registrado en dominio '" << name << "'." << endl;
        return;
    }

    // No es ni Dominio ni Dispositivo
    cout << "Error: tipo de componente desconocido." << endl;
}




void CentralHub::agregar_escena(shared_ptr<Escena> scene) {
    // En un vector, buscamos manualmente si el puntero ya existe
    for (const auto& s : scenes) {
        if (s == scene || s->getName() == scene->getName()) {
            cout << "Error: La escena ya existe en el Hub." << endl;
            return;
        }
    }
    scenes.push_back(scene);
}


//! REVISAR ESTA SOLUCION
void CentralHub::borrar_escena(const std::string& name) {
    for (auto it = scenes.begin(); it != scenes.end(); ) {
        if ((*it)->getName() == name) {
            it = scenes.erase(it); // ✔ devuelve el siguiente iterador
        } else {
            ++it;
        }
    }
}

void CentralHub::ejecutar_escena(const string& name) {
    // Usamos un iterador para poder borrar el elemento mientras recorremos
    for (auto it = scenes.begin(); it != scenes.end(); ++it) {
        // Asumiendo que Escena tiene un método getName()
        if ((*it)->getName() == name) {
            (*it)->ejecutar(Root);
            
            cout << "Escena '" << name << "' ejecutada." << endl;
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
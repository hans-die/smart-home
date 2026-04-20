#include "../include/ControlHub.h"
#include <algorithm> 
using namespace std;

void CentralHub::setRoot(shared_ptr<Dominio> Rootu) {
    Root = Rootu;
}

void CentralHub::registrar(shared_ptr<IComponent> object, const string& domainName) {
    if (!object) {
        cout << "Error: objeto nulo, no se puede registrar." << endl;
        return;
    }

    // Caso 1: Dominios
    auto dom = dynamic_pointer_cast<Dominio>(object);
    if (dom) {
        // No puede haber 2 dominios con el mismo nombre
        for (auto& d : domains) {
            if (d->getName() == dom->getName()) {
                cout << "Error: ya existe un dominio con el nombre '" 
                     << dom->getName() << "'." << endl;
                return;
            }
        }
        domains.push_back(dom); // se registra
        devices[dom->getName()]; // agrego a map para poder insertar dispositivos
        cout << "Dominio '" << dom->getName() 
             << "' registrado en el Hub." << endl;
        return;
    }

    // Caso 2: Dispositivo
    auto dev = dynamic_pointer_cast<Dispositivo>(object);
    if (dev) {
        // Validamos que se haya especificado el dominio contenedor
        if (domainName.empty()) {
            cout << "Error: debe especificar el dominio al registrar el dispositivo '" 
                 << dev->getName() << "'." << endl;
            return;
        }

        // Validamos que el dominio este registrado en el Hub.
        // Aprovechamos que el map tiene una entrada por cada dominio registrado.
        auto it = devices.find(domainName);
        if (it == devices.end()) {
            cout << "Error: el dominio '" << domainName 
                 << "' no esta registrado en el Hub." << endl;
            return;
        }

        // Buscamos si alguno tiene mismo nombre (no se puede)
        for (auto& existente : it->second) {
            if (existente->getName() == dev->getName()) {
                cout << "Error: ya existe un dispositivo con el nombre '" 
                     << dev->getName() << "' en el dominio '" 
                     << domainName << "'." << endl;
                return;
            }
        }

        // Se registra el dispositivo
        it->second.push_back(dev);
        cout << "Dispositivo '" << dev->getName() 
             << "' registrado en el dominio '" << domainName << "'." << endl;
        return;
    }

    cout << "Error: tipo de componente desconocido." << endl;
};

void CentralHub::agregar_escena(shared_ptr<Escena> scene) {
    if (!scene) {
        cout << "Error: escena nula." << endl;
        return;
    }
    // En un vector, buscamos manualmente si el puntero ya existe
    for (const auto& s : scenes) {
        if (s == scene || s->getName() == scene->getName()) {
            cout << "Error: La escena ya existe en el Hub." << endl;
            return;
        }
    }
    scenes.push_back(scene);
}

void CentralHub::ejecutar_escena(const string& name) {
    if (!Root) {
        cout << "Error: no se puede ejecutar escenas sin un Root definido." << endl;
        return;
    }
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
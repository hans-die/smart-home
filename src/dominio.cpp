#include "../include/dominio.h"


void Dominio::activate(){
    activateAll();
        }
        
void Dominio::deactivate(){
    deactivateAll();
        }

string Dominio::getName(){
    return name;
        }

void Dominio::show(int indent){
    for (int i = 0; i < indent; i++) cout << "--";
    cout <<"Dominio: "<< name << endl;
    for (auto& child : children){
        child->show(indent + 1); // if the children is a device, the other show() is called
    }

}

void Dominio::add(shared_ptr<IComponent> comp) {
    for (const auto& child : children) {
        if (child->getName() == comp->getName()) {
            cout << "Error: ya existe un componente con el nombre '" 
                 << comp->getName() << "' en el dominio " << name << endl;
            return;
        }
    }
    children.push_back(comp);
}


//! Se eliminan los dispositivos si elimino Cocina?
void Dominio::remove(shared_ptr<IComponent> comp) {
    auto result = find(children.begin(), children.end(), comp);
    if (result != children.end()) {
        children.erase(result);
    } else {
        cout << "Error: componente '" << comp->getName() 
             << "' no encontrado en el dominio " << name << endl;
    }
}

void Dominio::editState(const string& deviceName, int newValue, const string& newBrand, const string& newName, bool active) {
    for (auto& component : children) { 
        // 1. Intentamos ver si es un Dispositivo
        auto device = dynamic_cast<Dispositivo*>(component.get());
        if (device) {
            if (device->getName() == deviceName) {
                device->setBrand(newBrand);
                device->setValue(newValue);
                device->setName(newName);
                if (active) device->activate(); 
                else device->deactivate();
                return;
            }
        } 

        // 2. Intentamos ver si es otro Dominio (Recursión)
        else {
            auto subDomain = dynamic_cast<Dominio*>(component.get());
            if (subDomain) {
                // El sub-dominio busca en sus propios hijos
                subDomain->editState(deviceName, newValue, newBrand, newName, active);
            }
        }
    }    
}

const vector<shared_ptr<IComponent>>& Dominio::getBranch() const {
    return children;
}

void Dominio::activateAll(){
    for (auto& device : children){ // trabajo directo con el original (por eso uso &)
        device->activate();
    }
}
void Dominio::deactivateAll(){
    for (auto& device : children){ 
        device->deactivate();
    }
}
void Dominio::activateSelected(const vector<string>& names){
    for (auto& device : children){
        auto result = find(names.begin(), names.end(), device->getName());
        if (result != names.end()) device->activate();
    }
}
void Dominio::deactivateSelected(const vector<string>& names){
    for (auto& device : children){
        auto result = find(names.begin(), names.end(), device->getName());
        if (result != names.end()) device->deactivate();
    }
};


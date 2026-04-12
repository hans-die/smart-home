#include <iostream>
#include <string>
#include <vector>
#include <set>
#include "devices.h"
#include <algorithm>
using namespace std;


class Dominio : public IComponent{
    private:
        string name;
        vector<shared_ptr<IComponent>> child; // chequear

    public:
        void activate() override {
            activateAll();
        }
        void deactivate() override {
            deactivateAll();
        }
        string getName() override{
            return name;
        }

        // Agrega dispositivo al dominio
        void add(shared_ptr<IComponent> comp){
            child.push_back(comp);
        } 
        void remove(shared_ptr<IComponent> comp){
            auto result = find(child.begin(), child.end(), comp);
            child.erase(result);
        }
        //! Cambios Santos
        void editState(string deviceName, int newValue, string newBrand, string newName, bool active) {
            for (auto& component : child) {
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

        const vector<shared_ptr<IComponent>>& getBranch() const {
            return child;
        }
        //! Terminan cambios santos
        void activateAll(){
            for (auto& device : child ){ // trabajo directo con el original (por eso uso &)
                device->activate();
            }
        }
        void deactivateAll(){
            for (auto& device : child ){ // trabajo directo con el original (por eso uso &)
                device->deactivate();
            }
        }
        void activateSelected(vector<string> names){
            for (auto device : child){
                auto result = find(names.begin(), names.end(), device->getName());
                if (result != names.end()) device->activate();
            }
        }
        void deactivateSelected(vector<string> names){
            for (auto device : child){
                auto result = find(names.begin(), names.end(), device->getName());
                if (result != names.end()) device->deactivate();
            }
        }

};


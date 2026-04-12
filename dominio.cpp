#include <iostream>
#include <string>
#include <vector>
#include <set>
#include "borrador.cpp"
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
        void editState(string deviceName, int newValue, string newBrand){
            for (auto& device : child){
                auto comp = dynamic_cast<Dispositivo*>(device.get());
                if (!comp) continue;

                if (deviceName == comp->getName()){
                    comp->setBrand(newBrand);
                    comp->setValue(newValue);
                }
            }    
        }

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


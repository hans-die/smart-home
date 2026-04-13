#include "devices.h"
#include "dominio.cpp"
#include <map>

class Escena {
    private:
        string name;
        map<string, vector<State>> scene;
    public:
        Escena(string nameu) : name(nameu) {};
        string getName() {};
        void agregar_Instruccion(string domain, State device) {};
        void ejecutar(shared_ptr<IComponent> componente) {};

};

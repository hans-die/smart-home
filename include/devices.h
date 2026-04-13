#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <memory>
using namespace std;

// Struct para devolver el Estado de un Dispositvo
struct State {
    string name;
    string brand;
    bool active;
    int value;
};

class IComponent {
    public:
        virtual void activate() = 0;
        virtual void deactivate() = 0; //! Seria necesario si quiero apagar dispositivo
        virtual string getName() = 0; // Supongo que todo NOMBRE es un STRING
        virtual void show(int indent) = 0;
        virtual ~IComponent() {}

};

class Dispositivo : public IComponent {
    protected: // Ira bien protected para el name
        string name;
        string brand;
        bool active;
        int value;
    public: 
        Dispositivo(const string& nameu, const string& brandu, int valueu) : name(nameu), brand(brandu), active(false), value(valueu) {};
        //! Defino activate & deactivate para dispositivo generico (luego clases lo especifican)
        virtual void activate() override;
        // Asi queda definido para todas clases
        virtual void deactivate() override;
        //! Este capaz que haya que hacerle override
        virtual State getState(); //! Capaz devolver un Puntero sea mejor?
        // Metodos generales (no virtuales):
        string getName() override;
        void setBrand(const string& brandu);
        void setName(const string& nameu);
        void setValue(int valueu);
        virtual void show(int indent) override;
        

};

class Alarma : public Dispositivo {
    public:
        Alarma(const string& nameu, const string& brandu, int valueu) : Dispositivo(nameu, brandu, valueu) {};
        void activate() override;
};

class Termostato : public Dispositivo {
    public:
        Termostato(const string& nameu, const string& brandu, int valueu) : Dispositivo(nameu, brandu, valueu) {};
        // Traemos las versiones de activate del padre para que no se oculten
        //! Sugerencia Gemini para poder hacer OVERLOAD a activte de termostato
        void activate() override;
        //! FUNCIONA ESTE OVERLOAD PARA ACTIVATE SOLO EN LA CLASE TERMOSTATO?
        //! Con polimorfismo se complica xq si o si hay que hacer un dynamc_cast
        //! LO mantenemos y vemos si vale la pena tenerlo
};


class Lampara : public Dispositivo {
    public:
        Lampara(const string& nameu, const string& brandu, int valueu) : Dispositivo(nameu, brandu, valueu) {};
        void activate() override;
};

// Diferencia que tiene un array de colores disponibles y un parametro extra que dice en que color esta
class MultiColorLamp : public Lampara {
    private:
        set<string> colors = {"White", "Yellow", "Orange"}; //! Agregar Colores
        string curr_color = "White";
    public:
        MultiColorLamp(const string& nameu, const string& brandu, int valueu) : Lampara(nameu, brandu, valueu) {};
        void change_color(const string& new_color);
        void activate() override;
};

//! FALTA UN MODELO DE LAMPARA EXTRA, UNO DE ALARMA Y OTRO DE TERMOSTASTO


//! Hasta la linea 117 seria las consignas 1-3, faltaria agregar la validacion que
//! de que no haya dispositivos con el mismo nombre en el dominio


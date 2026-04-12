#include <iostream>
#include <string>
#include <vector>
#include <set>
using namespace std;

// Struct para devolver el Estado de un Dispositvo
using State = struct {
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
        virtual ~IComponent() {}
};

class Dispositivo : public IComponent {
    protected: // Ira bien protected para el name
        string name;
        string brand;
        bool active;
        int value;
    public: 
        Dispositivo(string nameu, string brandu, int valueu) : name(nameu), brand(brandu), value(valueu) {
                active = false;
            }
        //! Defino activate & deactivate para dispositivo generico (luego clases lo especifican)
        virtual void activate() override {
            if (active) {
                cout << "El dispositivo " << name << " ya esta activo." << endl;
                cout << "Si desea desactivarlo utilice deactivate()" << endl;
                return;
            }
            active = true;
            cout << "Dispositivo " << name << "activado" << endl;
        }
        // Asi queda definido para todas clases
        virtual void deactivate() override {
            if (!active) {
                cout << "El dispositivo " << name << " ya esta desactivado." << endl;
                cout << "Si desea activarlo utilice activate()" << endl;
                return;
            }
            active = false;
            cout << "Dispositivo " << name << "desactivado" << endl;
        }

        string getName() override {
            return name; //! Se pasa asi o por referencia?
        }


        //! Este capaz que haya que hacerle override
        virtual State getState() {
            State registro = {name, brand, active, value};
            return registro;
        } //! Capaz devolver un Puntero sea mejor?
};

class Alarma : public Dispositivo {
    public:
        void activate() override {
            if (active) {
                cout << "La alarma (" << name << ") ya esta activa hace " << value << endl;
                cout << "Para desactivarla utilice deactivate()" << endl;
                return;
            }
            active = true;
            value = 0;
            cout << "La alarma (" << name << ") se activará en 5, 4, 3, 2, 1, Alarma activada!" << endl;
        }
};

class Termostato : public Dispositivo {
    public:
        // Traemos las versiones de activate del padre para que no se oculten
        //! Sugerencia Gemini para poder hacer OVERLOAD a activte de termostato
        using Dispositivo::activate;

        void activate() override {
            if (active) {
                cout << "El Termostato (" << name <<") esta activo." << endl;
                cout << "A una temperatura de " << value << "grados Celsius" << endl;
                return;
            }
            active = true;
            cout << "El Termostato (" << name << ") fue activado." << endl;
            cout << "A una temperatura de " << value << "grados Celsius" << endl;
        }

        //! FUNCIONA ESTE OVERLOAD PARA ACTIVATE SOLO EN LA CLASE TERMOSTATO?
        //! Con polimorfismo se complica xq si o si hay que hacer un dynamc_cast
        //! LO mantenemos y vemos si vale la pena tenerlo
        void activate(int nueva_temperatura) {
            if (nueva_temperatura < 10 || nueva_temperatura > 30) {
                cout << "Error: Temperatura fuera de rango (10-30°C)" << endl;
                return;
            }
            value = nueva_temperatura;
            Termostato::activate(); // Reutiliza la lógica de activación e impresión //! Sugerencia Gemini
        }
};

class Lampara : public Dispositivo {
    public:
        Lampara(string nameu, string brandu, int valueu) : Dispositivo(nameu, brandu, valueu) {};
        void activate() override {
            if (active) {
                cout << "La Lampara (" << name << ") ya esta activada." << endl;
                cout << "A una intensidad de " << value << endl;
                return;
            }
            active = true;
            cout << "La Lampara (" << name << ") fue activada." << endl;
            cout << "A una intensidad de " << value << endl;
        }
};

// Diferencia que tiene un array de colores disponibles y un parametro extra que dice en que color esta
class MultiColorLamp : public Lampara {
    private:
        set<string> colors; //! CAPAZ QUE SET NO ES LA MEJOR OPCION
        string curr_color;
    public:
        //! El usuario debe ser el encargado de pasar los colores, o los eligo yo directamente?
        MultiColorLamp(string nameu, string brandu, int valueu, 
            const set<string>& colorsu = {"White", "Yellow", "Orange"}, string curr_coloru = "White") 
        : Lampara(nameu, brandu, valueu), colors(colorsu), curr_color(curr_coloru) {};
        void change_color(string new_color) {
            if (colors.count(new_color)) {
                curr_color = new_color;
                cout << "El color pasa a ser: " << curr_color << endl;
            } else {
                cout << "Color no disponible" << endl;
            }
        }
        void activate() override {
            Lampara::activate();
            cout << "Color actual: " << curr_color << endl;
        }
};

// Diferencia que tiene un array de colores disponibles y un parametro extra que dice en que color esta
class MultiColorLamp : public Lampara {
    private:
        set<string> colors; //! CAPAZ QUE SET NO ES LA MEJOR OPCION
        string curr_color;
    public:
        //! El usuario debe ser el encargado de pasar los colores, o los eligo yo directamente?
        MultiColorLamp(string nameu, string brandu, int valueu, 
            const set<string>& colorsu = {"White", "Yellow", "Orange"}, string curr_coloru = "White") 
        : Lampara(nameu, brandu, valueu), colors(colorsu), curr_color(curr_coloru) {};
        void change_color(string new_color) {
            if (colors.count(new_color)) {
                curr_color = new_color;
                cout << "El color pasa a ser: " << curr_color << endl;
            } else {
                cout << "Color no disponible" << endl;
            }
        }
        void activate() override {
            Lampara::activate();
            cout << "Color actual: " << curr_color << endl;
        }
};

//! FALTA UN MODELO DE LAMPARA EXTRA, UNO DE ALARMA Y OTRO DE TERMOSTASTO


//! Hasta la linea 117 seria las consignas 1-3, faltaria agregar la validacion que
//! de que no haya dispositivos con el mismo nombre en el dominio
#include "../include/devices.h"
void Dispositivo::activate() {
            if (active) {
                cout << "El dispositivo " << name << " ya esta activo." << endl;
                cout << "Si desea desactivarlo utilice deactivate()" << endl;
                return;
            }
            active = true;
            cout << "Dispositivo " << name << "activado" << endl;
        }

void Dispositivo::deactivate() {
        if (!active) {
                cout << "El dispositivo " << name << " ya esta desactivado." << endl;
                cout << "Si desea activarlo utilice activate()" << endl;
                return;
            }
            active = false;
            cout << "Dispositivo " << name << "desactivado" << endl; 
}

string Dispositivo::getName() {
    return name;
}

State Dispositivo::getState() {
    State registro = {name, brand, active, value};
    return registro;
}

void Dispositivo::setName(string nameu) {
    name = nameu;
}
void Dispositivo::setBrand(string brandu) {
    brand = brandu;
}
void Dispositivo::setValue(int valueu) {
    value = valueu;
}



void Dispositivo::show(int indent){
    for(int i = 0; i < indent; i++) cout << "  ";
    string curr_active = active ? "ON" : "OFF";
    cout << " -> " << name << " (" << brand << ") " << "|" << curr_active << "| " << "Value: " << value << endl;
}
void Alarma::activate() {
    if (active) {
        cout << "La alarma (" << name << ") ya esta activa hace " << value << endl;
        cout << "Para desactivarla utilice deactivate()" << endl;
        return;
        }
    active = true;
    value = 0;
    cout << "La alarma (" << name << ") se activará en 5, 4, 3, 2, 1, Alarma activada!" << endl;
}

void Termostato::activate() {
    if (active) {
        cout << "El Termostato (" << name <<") esta activo." << endl;
        cout << "A una temperatura de " << value << "grados Celsius" << endl;
        return;
    }
    active = true;
    cout << "El Termostato (" << name << ") fue activado." << endl;
    cout << "A una temperatura de " << value << "grados Celsius" << endl;
}

void Termostato::activate(int nueva_temperatura) {
    if (nueva_temperatura < 10 || nueva_temperatura > 30) {
        cout << "Error: Temperatura fuera de rango (10-30°C)" << endl;
        return;
        }
    value = nueva_temperatura;
    Termostato::activate(); // Reutiliza la lógica de activación e impresión //! Sugerencia Gemini
}

void Lampara::activate() {
    if (active) {
        cout << "La Lampara (" << name << ") ya esta activada." << endl;
        cout << "A una intensidad de " << value << endl;
        return;
        }
    active = true;
    cout << "La Lampara (" << name << ") fue activada." << endl;
    cout << "A una intensidad de " << value << endl;
}


void MultiColorLamp::activate() {
    Lampara::activate();
    cout << "Color actual: " << curr_color << endl;
}

void MultiColorLamp::change_color(string new_color) {
    if (colors.count(new_color)) {
        curr_color = new_color;
        cout << "El color pasa a ser: " << curr_color << endl;
        } else {
            cout << "Color no disponible" << endl;
        }
}

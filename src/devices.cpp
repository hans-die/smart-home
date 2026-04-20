#include "../include/devices.h"
void Dispositivo::activate() {
            if (active) {
                cout << "El dispositivo " << name << " ya esta activo." << endl;
                cout << "Si desea desactivarlo utilice deactivate()" << endl;
                return;
            }
            active = true;
            cout << "Dispositivo " << name << " activado" << endl;
        }

void Dispositivo::deactivate() {
        if (!active) {
                cout << "El dispositivo " << name << " ya esta desactivado." << endl;
                cout << "Si desea activarlo utilice activate()" << endl;
                return;
            }
            active = false;
            cout << "Dispositivo " << name << " desactivado" << endl; 
}

string Dispositivo::getName() {
    return name;
}

State Dispositivo::getState() {
    State registro = {name, brand, active, value};
    return registro;
}

void Dispositivo::setName(const string& nameu) {
    name = nameu;
}
void Dispositivo::setBrand(const string& brandu) {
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

void Alarma::setValue(int valueu) {
    if (valueu == 0) return;   // reseteo silencioso
    cout << "El valor de la Alarma (" << name 
         << ") representa el tiempo desde su activacion en segundos "
         << "y no puede modificarse manualmente." << endl;
    cout << "Use activate() para reiniciar el contador a 0." << endl;
}

void Termostato::activate() {
    if (active) {
        cout << "El Termostato (" << name <<") esta activo." << endl;
        cout << "A una temperatura de " << value << " grados Celsius" << endl;
        return;
    }
    active = true;
    cout << "El Termostato (" << name << ") fue activado." << endl;
    cout << "A una temperatura de " << value << " grados Celsius" << endl;
}

void Termostato::setValue(int valueu) {
    if (valueu < 0 || valueu > 100) { // params arbitratios para temperatura
        cout << "Temperatura invalida, valida (0 - 100)" << endl;
    } else {
        value = valueu;
    }
}

void TV::activate() {
    if (active) {
        cout << "La TV " << name << " ya esta encendida" << endl;
        cout << "Canal: " << value << endl;
        return;
    }
    active = true;
    cout << "La TV " << name << " fue encendida" << endl;
    cout << "Canal: " << value << endl;
}

void TV::setValue(int valueu) {
    if (valueu <= 0 || valueu > 1000) { 
        cout << "Canal invalido, validos de 1-1000" << endl;
    } else {
        value = valueu;
    }
}

void Parlante::activate() {
    if (active) {
        cout << "Parlante " << name << " ya encendido" << endl;
        cout << "A volumen de " << value << endl;
        return;
    } 
    active = true;
    cout << "Parlante " << name << " encendido" << endl;
    cout << "A volumen de " << value << endl;    
}

void Parlante::setValue(int valueu) {
    if (valueu < 0 || valueu > 100) {
        cout << "Volumen invalido, valido de 0-100" << endl;
    } else {
        value = valueu;
    }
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
    if (active) {
            cout << "La Lampara (" << name << ") ya esta activada." << endl;
            cout << "Con un color en valor decimal: " << value << endl;
            return;
        }   
    active = true; 
    cout << "La Lampara (" << name << ") fue activada." << endl;
    cout << "Color actual en valor decimal: " << value << endl;
}

void QuadColorLamp::activate() {
    if (active) {
            cout << "La Lampara (" << name << ") ya esta activada." << endl;
            cout << "Con color: " << colors[value-1] << endl;
            return;
        }   
    active = true; 
    cout << "La Lampara (" << name << ") fue activada." << endl;
    cout << "Color actual " << colors[value-1] << endl;
}

void QuadColorLamp::setValue(int valueu) {
    if (valueu > 4 || valueu < 1) { 
        cout << "Valor invalido (solo se permite de 1-4)" << endl;
        cout << "White (1), Blue (2), Red (3), Green (4)." << endl;
    } else {
        value = valueu;
    }
}
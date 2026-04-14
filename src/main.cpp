#include "../include/devices.h"
#include "../include/dominio.h"
#include "../include/factory.h"
#include "../include/escena.h"
#include "../include/ControlHub.h"
#include "../src/menu.cpp"
#include <functional>
#include <limits>

// =============================================
//  UTILIDADES
// =============================================

// Leer string con espacios (cin >> no sirve para nombres con espacios)
string leerLinea(const string& prompt) {
    string input;
    cout << prompt;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, input);
    return input;
}

// Leer int con validacion
int leerInt(const string& prompt) {
    int val;
    cout << prompt;
    while (!(cin >> val)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida. " << prompt;
    }
    return val;
}

// Leer double con validacion
double leerDouble(const string& prompt) {
    double val;
    cout << prompt;
    while (!(cin >> val)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida. " << prompt;
    }
    return val;
}

// =============================================
//  MAIN
// =============================================

int main(){
    // --- Sistema base ---
    auto hub = make_shared<CentralHub>();

    // Factories disponibles
    vector<shared_ptr<DeviceFactory>> fabricas;
    fabricas.push_back(make_shared<LampFactory>());
    fabricas.push_back(make_shared<ThermoFactory>());
    fabricas.push_back(make_shared<AlarmFactory>());

    // Registro de dominios (para poder listarlos y buscarlos)
    vector<shared_ptr<Dominio>> dominios;
    shared_ptr<Dominio> root = nullptr;

    // Registro de dispositivos creados (para poder borrarlos/editarlos)
    vector<shared_ptr<Dispositivo>> dispositivos;

    // Registro de escenas
    vector<shared_ptr<Escena>> escenas;

    // =============================================
    //  FUNCIONES LAMBDA AUXILIARES
    // =============================================

    // Mostrar lista de dominios existentes
    auto mostrarDominios = [&]() {
        if (dominios.empty()) {
            cout << "\n  No hay dominios creados." << endl;
            return;
        }
        cout << "\n  Dominios existentes:" << endl;
        for (size_t i = 0; i < dominios.size(); i++) {
            cout << "    " << (i+1) << ". " << dominios[i]->getName() << endl;
        }
    };

    // Buscar dominio por nombre
    auto buscarDominio = [&](const string& nombre) -> shared_ptr<Dominio> {
        for (auto& d : dominios) {
            if (d->getName() == nombre) return d;
        }
        return nullptr;
    };

    // Seleccionar un dominio de la lista
    auto seleccionarDominio = [&]() -> shared_ptr<Dominio> {
        if (dominios.empty()) {
            cout << "\n  No hay dominios creados. Cree uno primero." << endl;
            return nullptr;
        }
        mostrarDominios();
        int idx = leerInt("\n  Seleccione dominio (numero): ");
        if (idx < 1 || idx > (int)dominios.size()) {
            cout << "  Seleccion invalida." << endl;
            return nullptr;
        }
        return dominios[idx - 1];
    };

    // =============================================
    //  SUBMENU: CREAR DOMINIO
    // =============================================

    auto crearDominio = [&]() {
        string nombre = leerLinea("\n  Nombre del nuevo dominio: ");
        
        // Verificar que no exista
        if (buscarDominio(nombre)) {
            cout << "  Error: ya existe un dominio con el nombre '" << nombre << "'." << endl;
            return;
        }

        auto nuevo = make_shared<Dominio>(nombre);
        
        // Si no hay root, este es el root
        if (!root) {
            root = nuevo;
            hub->setRoot(root);
            cout << "  Dominio '" << nombre << "' creado como RAIZ del sistema." << endl;
        } else {
            // Preguntar a que dominio padre agregarlo
            cout << "\n  Seleccione dominio PADRE para '" << nombre << "':" << endl;
            auto padre = seleccionarDominio();
            if (!padre) return;
            padre->add(nuevo);
            cout << "  Dominio '" << nombre << "' agregado dentro de '" << padre->getName() << "'." << endl;
        }
        dominios.push_back(nuevo);
    };

    // =============================================
    //  SUBMENU: BORRAR DOMINIO
    // =============================================

    auto borrarDominio = [&]() {
        if (dominios.empty()) {
            cout << "\n  No hay dominios para borrar." << endl;
            return;
        }
        mostrarDominios();
        int idx = leerInt("\n  Seleccione dominio a borrar (numero): ");
        if (idx < 1 || idx > (int)dominios.size()) {
            cout << "  Seleccion invalida." << endl;
            return;
        }
        auto objetivo = dominios[idx - 1];

        if (objetivo == root) {
            cout << "  Advertencia: esta borrando el dominio RAIZ." << endl;
            root = nullptr;
            hub->setRoot(nullptr);
        }
        
        // Remover del padre si existe
        for (auto& d : dominios) {
            if (d != objetivo) {
                d->remove(objetivo); // Si no es hijo, remove no hace nada (imprime error, pero no pasa nada)
            }
        }
        
        dominios.erase(dominios.begin() + (idx - 1));
        cout << "  Dominio '" << objetivo->getName() << "' eliminado." << endl;
    };

    // =============================================
    //  SUBMENU: CREAR DISPOSITIVO
    // =============================================

    auto crearDispositivo = [&]() {
        // 1. Verificar que haya dominios
        if (dominios.empty()) {
            cout << "\n  No hay dominios creados. Debe crear al menos un dominio primero." << endl;
            return;
        }

        // 2. Mostrar catalogo
        cout << "\n  === CATALOGO DE DISPOSITIVOS ===" << endl;
        cout << "    1.0 - Lampara Regular" << endl;
        cout << "    1.1 - Lampara Multicolor" << endl;
        cout << "    2.0 - Termostato" << endl;
        cout << "    3.0 - Alarma" << endl;
        
        double tipo = leerDouble("\n  Seleccione tipo (ej: 1.1): ");

        // 3. Datos del dispositivo
        string nombre = leerLinea("  Nombre del dispositivo: ");
        string marca = leerLinea("  Marca: ");
        int valor = leerInt("  Valor inicial (color/temp/tiempo): ");

        // 4. Buscar la factory correcta
        DeviceFactory* factoryCorrecta = nullptr;
        for (auto& f : fabricas) {
            if (f->getType() == (int)tipo) {
                factoryCorrecta = f.get();
                break;
            }
        }

        if (!factoryCorrecta) {
            cout << "  Error: tipo de dispositivo no reconocido." << endl;
            return;
        }

        // 5. Crear dispositivo
        DeviceData data = {tipo, nombre, marca, valor};
        Dispositivo* rawDevice = factoryCorrecta->createDevice(data);
        shared_ptr<Dispositivo> device(rawDevice);

        // 6. Elegir dominio destino
        cout << "\n  Seleccione dominio donde agregar el dispositivo:" << endl;
        auto dominio = seleccionarDominio();
        if (!dominio) {
            cout << "  Dispositivo descartado." << endl;
            return;
        }

        // 7. Agregar al dominio
        dominio->add(device);
        dispositivos.push_back(device);
        cout << "  Dispositivo '" << nombre << "' creado y agregado a '" << dominio->getName() << "'." << endl;
    };

    // =============================================
    //  SUBMENU: BORRAR DISPOSITIVO
    // =============================================

    auto borrarDispositivo = [&]() {
        if (dispositivos.empty()) {
            cout << "\n  No hay dispositivos creados." << endl;
            return;
        }

        cout << "\n  Dispositivos existentes:" << endl;
        for (size_t i = 0; i < dispositivos.size(); i++) {
            State s = dispositivos[i]->getState();
            string estado = s.active ? "ON" : "OFF";
            cout << "    " << (i+1) << ". " << s.name << " (" << s.brand << ") [" << estado << "]" << endl;
        }

        int idx = leerInt("\n  Seleccione dispositivo a borrar (numero): ");
        if (idx < 1 || idx > (int)dispositivos.size()) {
            cout << "  Seleccion invalida." << endl;
            return;
        }

        auto objetivo = dispositivos[idx - 1];

        // Remover de todos los dominios (no sabemos en cual esta)
        for (auto& d : dominios) {
            d->remove(objetivo);
        }

        dispositivos.erase(dispositivos.begin() + (idx - 1));
        cout << "  Dispositivo '" << objetivo->getName() << "' eliminado." << endl;
    };

    // =============================================
    //  SUBMENU: EDITAR DISPOSITIVO
    // =============================================

    auto editarDispositivo = [&]() {
        if (dispositivos.empty()) {
            cout << "\n  No hay dispositivos creados." << endl;
            return;
        }

        cout << "\n  Dispositivos existentes:" << endl;
        for (size_t i = 0; i < dispositivos.size(); i++) {
            State s = dispositivos[i]->getState();
            string estado = s.active ? "ON" : "OFF";
            cout << "    " << (i+1) << ". " << s.name << " (" << s.brand << ") [" << estado << "] Valor: " << s.value << endl;
        }

        int idx = leerInt("\n  Seleccione dispositivo a editar (numero): ");
        if (idx < 1 || idx > (int)dispositivos.size()) {
            cout << "  Seleccion invalida." << endl;
            return;
        }

        auto device = dispositivos[idx - 1];
        State actual = device->getState();

        cout << "\n  Editando: " << actual.name << endl;
        cout << "  (Deje vacio para mantener el valor actual)" << endl;

        string nuevoNombre = leerLinea("  Nuevo nombre [" + actual.name + "]: ");
        if (nuevoNombre.empty()) nuevoNombre = actual.name;

        string nuevaMarca = leerLinea("  Nueva marca [" + actual.brand + "]: ");
        if (nuevaMarca.empty()) nuevaMarca = actual.brand;

        int nuevoValor = leerInt("  Nuevo valor [" + to_string(actual.value) + "]: ");

        device->setName(nuevoNombre);
        device->setBrand(nuevaMarca);
        device->setValue(nuevoValor);

        cout << "  Dispositivo actualizado." << endl;
    };

    // =============================================
    //  SUBMENU: ACTIVAR/DESACTIVAR
    // =============================================

    auto activarDispositivo = [&]() {
        if (dispositivos.empty()) {
            cout << "\n  No hay dispositivos creados." << endl;
            return;
        }
        cout << "\n  Dispositivos:" << endl;
        for (size_t i = 0; i < dispositivos.size(); i++) {
            State s = dispositivos[i]->getState();
            string estado = s.active ? "ON" : "OFF";
            cout << "    " << (i+1) << ". " << s.name << " [" << estado << "]" << endl;
        }
        int idx = leerInt("\n  Seleccione dispositivo a activar (numero): ");
        if (idx < 1 || idx > (int)dispositivos.size()) {
            cout << "  Seleccion invalida." << endl;
            return;
        }
        dispositivos[idx - 1]->activate();
    };

    auto desactivarDispositivo = [&]() {
        if (dispositivos.empty()) {
            cout << "\n  No hay dispositivos creados." << endl;
            return;
        }
        cout << "\n  Dispositivos:" << endl;
        for (size_t i = 0; i < dispositivos.size(); i++) {
            State s = dispositivos[i]->getState();
            string estado = s.active ? "ON" : "OFF";
            cout << "    " << (i+1) << ". " << s.name << " [" << estado << "]" << endl;
        }
        int idx = leerInt("\n  Seleccione dispositivo a desactivar (numero): ");
        if (idx < 1 || idx > (int)dispositivos.size()) {
            cout << "  Seleccion invalida." << endl;
            return;
        }
        dispositivos[idx - 1]->deactivate();
    };

    auto activarTodosDominio = [&]() {
        cout << "\n  Seleccione dominio para activar todos sus dispositivos:" << endl;
        auto dom = seleccionarDominio();
        if (dom) {
            dom->activateAll();
            cout << "  Todos los dispositivos de '" << dom->getName() << "' activados." << endl;
        }
    };

    auto desactivarTodosDominio = [&]() {
        cout << "\n  Seleccione dominio para desactivar todos sus dispositivos:" << endl;
        auto dom = seleccionarDominio();
        if (dom) {
            dom->deactivateAll();
            cout << "  Todos los dispositivos de '" << dom->getName() << "' desactivados." << endl;
        }
    };

    // =============================================
    //  SUBMENU: ESCENAS
    // =============================================

    auto crearEscena = [&]() {
        string nombre = leerLinea("\n  Nombre de la escena: ");
        
        // Verificar que no exista
        for (auto& e : escenas) {
            if (e->getName() == nombre) {
                cout << "  Error: ya existe una escena con ese nombre." << endl;
                return;
            }
        }

        auto nueva = make_shared<Escena>(nombre);
        escenas.push_back(nueva);
        hub->agregar_escena(nueva);
        cout << "  Escena '" << nombre << "' creada." << endl;
    };

    auto agregarInstruccion = [&]() {
        if (escenas.empty()) {
            cout << "\n  No hay escenas creadas. Cree una primero." << endl;
            return;
        }
        if (dominios.empty()) {
            cout << "\n  No hay dominios creados." << endl;
            return;
        }

        // Seleccionar escena
        cout << "\n  Escenas disponibles:" << endl;
        for (size_t i = 0; i < escenas.size(); i++) {
            cout << "    " << (i+1) << ". " << escenas[i]->getName() << endl;
        }
        int idxEscena = leerInt("\n  Seleccione escena (numero): ");
        if (idxEscena < 1 || idxEscena > (int)escenas.size()) {
            cout << "  Seleccion invalida." << endl;
            return;
        }
        auto escena = escenas[idxEscena - 1];

        // Seleccionar dominio destino
        cout << "\n  Seleccione dominio para la instruccion:" << endl;
        auto dominio = seleccionarDominio();
        if (!dominio) return;

        // Datos del State
        string nombreDisp = leerLinea("  Nombre del dispositivo: ");
        string marca = leerLinea("  Marca: ");
        int valor = leerInt("  Valor: ");
        int activoInt = leerInt("  Activo (1=si, 0=no): ");
        bool activo = (activoInt == 1);

        State instruccion = {nombreDisp, marca, activo, valor};
        escena->agregar_Instruccion(dominio->getName(), instruccion);
        cout << "  Instruccion agregada a escena '" << escena->getName() << "'." << endl;
    };

    auto ejecutarEscena = [&]() {
        if (escenas.empty()) {
            cout << "\n  No hay escenas disponibles." << endl;
            return;
        }
        cout << "\n  Escenas disponibles:" << endl;
        for (size_t i = 0; i < escenas.size(); i++) {
            cout << "    " << (i+1) << ". " << escenas[i]->getName() << endl;
        }
        int idx = leerInt("\n  Seleccione escena a ejecutar (numero): ");
        if (idx < 1 || idx > (int)escenas.size()) {
            cout << "  Seleccion invalida." << endl;
            return;
        }
        string nombre = escenas[idx - 1]->getName();
        hub->ejecutar_escena(nombre);
        
        // Remover de nuestro registro local tambien (porque ejecutar_escena la borra del hub)
        escenas.erase(escenas.begin() + (idx - 1));
    };

    // =============================================
    //  ARMADO DE MENUS
    // =============================================

    // --- Menu Dominios ---
    Menu menuDominios("Gestionar Dominios", "\033[36m"); // cyan
    menuDominios.addOption("Crear dominio", crearDominio);
    menuDominios.addOption("Borrar dominio", borrarDominio);
    menuDominios.addOption("Listar dominios", [&](){ 
        mostrarDominios(); 
    });
    menuDominios.addOption("Volver", [](){});

    // --- Menu Crear/Borrar/Editar Dispositivos ---
    Menu menuDisp("Gestionar Dispositivos", "\033[33m"); // amarillo
    menuDisp.addOption("Crear dispositivo", crearDispositivo);
    menuDisp.addOption("Borrar dispositivo", borrarDispositivo);
    menuDisp.addOption("Editar dispositivo", editarDispositivo);
    menuDisp.addOption("Activar dispositivo", activarDispositivo);
    menuDisp.addOption("Desactivar dispositivo", desactivarDispositivo);
    menuDisp.addOption("Activar todos (por dominio)", activarTodosDominio);
    menuDisp.addOption("Desactivar todos (por dominio)", desactivarTodosDominio);
    menuDisp.addOption("Volver", [](){});

    // --- Menu Escenas ---
    Menu menuEscenas("Gestionar Escenas", "\033[32m"); // verde
    menuEscenas.addOption("Crear escena", crearEscena);
    menuEscenas.addOption("Agregar instruccion", agregarInstruccion);
    menuEscenas.addOption("Ejecutar escena", ejecutarEscena);
    menuEscenas.addOption("Volver", [](){});

    // --- Menu Principal ---
    Menu menuPrincipal("Smart Home System", "\033[34m"); // azul
    menuPrincipal.addOption("Mostrar estado del sistema", [&](){ 
        if (root) {
            hub->printState(); 
        } else {
            cout << "\n  No hay dominios creados. El sistema esta vacio." << endl;
        }
    });
    menuPrincipal.addOption("Gestionar Dominios", [&](){ menuDominios.userInteraction(); });
    menuPrincipal.addOption("Gestionar Dispositivos", [&](){ menuDisp.userInteraction(); });
    menuPrincipal.addOption("Gestionar Escenas", [&](){ menuEscenas.userInteraction(); });
    menuPrincipal.addOption("Salir", [](){
    system("clear");
    cout << "\033[31m";
    cout << "+==============================+" << endl;
    cout << "|                              |" << endl;
    cout << "|        Hasta luego!          |" << endl;
    cout << "|    Smart Home System Off     |" << endl;
    cout << "|                              |" << endl;
    cout << "+==============================+" << endl;
    cout << "\033[0m";
});

    // --- Arrancar ---
    menuPrincipal.userInteraction();

    return 0;
}
# 🏠 Sistema de Casa Inteligente

> TP1 — **Paradigmas de Programación** (I102) · 1er Cuatrimestre 2026

Implementación en **C++17** de la columna vertebral arquitectónica de un sistema de casa inteligente. No modelamos hardware: proveemos una capa lógica de comandos que gestiona dispositivos, los organiza jerárquicamente en dominios (habitaciones, pisos, zonas) y permite automatizar su comportamiento con escenas configurables.

---

## Patrones aplicados

- **Composite** → dispositivos y dominios se tratan de forma uniforme a través de la interfaz `IComponent`. Una casa contiene pisos, los pisos contienen habitaciones, las habitaciones contienen dispositivos (o más habitaciones). Todo responde al mismo contrato.
- **Factory Method** → la creación de dispositivos está desacoplada de sus clases concretas. El cliente sólo conoce `DeviceFactory::create(...)` y un `enum class DeviceType`.

Sobre esa base se monta un **`CentralHub`** (administración global + registro de dominios/dispositivos/escenas) y una clase **`Escena`** que guarda rutinas de activación/desactivación y las aplica sobre el árbol.

---

## Estructura

```
pdp-tp1-dietrich-bunge-1/
├── Makefile
├── include/
│   ├── CentralHub.h
│   ├── devices.h
│   ├── dominio.h
│   ├── escena.h
│   └── factory.h
└── src/
    ├── CentralHub.cpp
    ├── devices.cpp
    ├── dominio.cpp
    ├── escena.cpp
    ├── factory.cpp
    └── testing.cpp
```

---

## ⚙️ Compilación y ejecución

Desde la raíz del proyecto:

```bash
make         # compila y genera el ejecutable 'testing'
make run     # compila y ejecuta en un solo paso
make clean   # borra el ejecutable
```

Alternativa sin Makefile (desde `src/`):

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic *.cpp -o testing && ./testing
```

---

## Clases principales

| Clase | Rol |
|---|---|
| `IComponent` | Interfaz común: `activate`, `deactivate`, `getName`, `show`. |
| `Dispositivo` | Clase abstracta con los atributos comunes (nombre, marca, estado, valor). |
| `Lampara`, `MultiColorLamp`, `QuadColorLamp`, `Termostato`, `Alarma`, `TV`, `Parlante` | Subclases concretas; cada una interpreta `value` a su manera. |
| `Dominio` | Nodo compuesto del árbol. `add`, `remove`, `activateAll/Selected`, `editState`, etc. |
| `Escena` | Guarda instrucciones indexadas por dominio (`map<string, vector<State>>`) y las aplica. |
| `CentralHub` | Registro global, catálogo de escenas, validación de unicidad y punto de impresión. |
| `DeviceFactory` + subclases | Factory Method; crean dispositivos a partir de un `DeviceData`. |

---

## Gestión de memoria

- Todo el sistema usa `std::shared_ptr` — no hay `new`/`delete` manuales.
- Las factories devuelven `shared_ptr<Dispositivo>` vía `make_shared`.
- Ownership estrictamente descendente (Root → dominios → dispositivos), sin ciclos.
- Verificado con **`leaks`** (macOS): **0 fugas sobre 189 asignaciones**.

---

## Testing

`testing.cpp` arma una estructura completa:

- **15 dispositivos** cubriendo los 7 tipos.
- **10 dominios** en jerarquía de 4 niveles (`Casa > PlantaBaja > Living > BanoLiving`).
- Nombres de dispositivos repetidos en distintos dominios para validar unicidad local.
- **2 escenas** (`Noche` y `Salir`) ejecutadas secuencialmente.
- Creación exclusiva vía `DeviceFactory::create`.

---

## Compilación estricta

Compila sin warnings con `-Wall -Wextra -Wpedantic` en `-std=c++17`. Destructores virtuales, `override` en todas las sobreescrituras y cero variables sin uso.

---

## 👥 Autores

**Santos Bunge** · **Hans Dietrich**

---

📝 Nota: Este proyecto fue realizado para la materia [Paradigmas de la programacion] en la [Universidad de San Andres]. El enunciado y la estructura base fueron provistos por la cátedra, y la resolución de la lógica en C++ es de mi autoría.

*Fecha de entrega: 21 de abril de 2026*

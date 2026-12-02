// core/DiccionarioLista.cpp
#include "DiccionarioLista.h"
#include "Texto.h"

DiccionarioLista::DiccionarioLista() : primero(nullptr), ultimo(nullptr), cantidad(0) {}

DiccionarioLista::~DiccionarioLista() {
    while (primero != nullptr) {
        Nodo* aBorrar = primero;
        primero = primero->siguiente;
        delete aBorrar;
    }
}

// O(1) + O(m) para calcular la clave.
bool DiccionarioLista::insertar(const std::string& palabra) {
    std::string clave = normalizarClave(palabra);
    if (clave.empty()) return false;
    Nodo* nuevo = new Nodo(palabra, clave);
    if (ultimo == nullptr) {
        primero = nuevo;
    } else {
        ultimo->siguiente = nuevo;
    }
    ultimo = nuevo;
    cantidad++;
    return true;
}

// O(n·m): compara contra TODAS las palabras.
bool DiccionarioLista::contiene(const std::string& palabra) const {
    std::string clave = normalizarClave(palabra);
    for (Nodo* actual = primero; actual != nullptr; actual = actual->siguiente) {
        if (actual->clave == clave) return true;
    }
    return false;
}

// O(n·m): revisa si CADA palabra empieza con el prefijo.
int DiccionarioLista::contarConPrefijo(const std::string& prefijo) const {
    std::string clave = normalizarClave(prefijo);
    int total = 0;
    for (Nodo* actual = primero; actual != nullptr; actual = actual->siguiente) {
        if (empiezaCon(actual->clave, clave)) total++;
    }
    return total;
}

// O(n·m) en el peor caso. Salen en el orden del archivo (alfabético).
void DiccionarioLista::sugerir(const std::string& prefijo, int maximo, ListaPalabras& salida) const {
    std::string clave = normalizarClave(prefijo);
    for (Nodo* actual = primero; actual != nullptr && salida.tamano() < maximo;
         actual = actual->siguiente) {
        if (empiezaCon(actual->clave, clave)) salida.agregar(actual->original);
    }
}

int DiccionarioLista::tamano() const { return cantidad; }

const char* DiccionarioLista::nombreVersion() const {
    return "Version inicial: lista enlazada, O(n*m)";
}

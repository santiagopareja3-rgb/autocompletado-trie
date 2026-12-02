// core/ListaPalabras.cpp
#include "ListaPalabras.h"

ListaPalabras::ListaPalabras() : primero(nullptr), ultimo(nullptr), cantidad(0) {}

ListaPalabras::~ListaPalabras() {
    vaciar();
}

// O(1): se engancha después del último.
void ListaPalabras::agregar(const std::string& palabra) {
    Nodo* nuevo = new Nodo(palabra);
    if (ultimo == nullptr) {
        primero = nuevo;
    } else {
        ultimo->siguiente = nuevo;
    }
    ultimo = nuevo;
    cantidad++;
}

// O(n)
bool ListaPalabras::contiene(const std::string& palabra) const {
    for (Nodo* actual = primero; actual != nullptr; actual = actual->siguiente) {
        if (actual->palabra == palabra) return true;
    }
    return false;
}

// Libera todos los nodos. Sin esto habría fuga de memoria.
void ListaPalabras::vaciar() {
    while (primero != nullptr) {
        Nodo* aBorrar = primero;
        primero = primero->siguiente;
        delete aBorrar;
    }
    ultimo = nullptr;
    cantidad = 0;
}

bool ListaPalabras::estaVacia() const { return primero == nullptr; }

int ListaPalabras::tamano() const { return cantidad; }

const ListaPalabras::Nodo* ListaPalabras::inicio() const { return primero; }

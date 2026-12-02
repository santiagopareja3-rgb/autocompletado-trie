// core/ColaNodosTrie.cpp
#include "ColaNodosTrie.h"

ColaNodosTrie::ColaNodosTrie() : frente(nullptr), final(nullptr), cantidad(0) {}

// Libera solo los nodos DE LA COLA. Los nodos del trie no le pertenecen
// a la cola (son del trie), por eso no se borran aquí.
ColaNodosTrie::~ColaNodosTrie() {
    while (frente != nullptr) {
        Nodo* aBorrar = frente;
        frente = frente->siguiente;
        delete aBorrar;
    }
}

void ColaNodosTrie::encolar(const NodoTrie* nodo) {
    Nodo* nuevo = new Nodo(nodo);
    if (final == nullptr) {
        frente = nuevo;
    } else {
        final->siguiente = nuevo;
    }
    final = nuevo;
    cantidad++;
}

const NodoTrie* ColaNodosTrie::desencolar() {
    if (frente == nullptr) return nullptr;
    Nodo* aBorrar = frente;
    const NodoTrie* dato = aBorrar->dato;
    frente = frente->siguiente;
    if (frente == nullptr) final = nullptr;
    delete aBorrar;
    cantidad--;
    return dato;
}

bool ColaNodosTrie::estaVacia() const { return frente == nullptr; }

int ColaNodosTrie::tamano() const { return cantidad; }

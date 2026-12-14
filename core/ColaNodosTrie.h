
#pragma once
#include "NodoTrie.h"

class ColaNodosTrie {
private:
    struct Nodo {
        const NodoTrie* dato;
        Nodo* siguiente;
        explicit Nodo(const NodoTrie* d) : dato(d), siguiente(nullptr) {}
    };
    Nodo* frente;
    Nodo* final;
    int cantidad;

public:
    ColaNodosTrie();
    ~ColaNodosTrie();

    ColaNodosTrie(const ColaNodosTrie&) = delete;
    ColaNodosTrie& operator=(const ColaNodosTrie&) = delete;

    void encolar(const NodoTrie* nodo);
    const NodoTrie* desencolar();   
    bool estaVacia() const;
    int tamano() const;
};

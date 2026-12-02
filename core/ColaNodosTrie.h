// core/ColaNodosTrie.h
// Cola FIFO enlazada de punteros a nodos del trie.
// Se usa para recorrer el trie por NIVELES (BFS) al generar sugerencias:
// así primero salen las palabras más CORTAS, que es lo que espera quien escribe.
//   encolar    -> O(1)
//   desencolar -> O(1)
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
    const NodoTrie* desencolar();   // nullptr si está vacía
    bool estaVacia() const;
    int tamano() const;
};

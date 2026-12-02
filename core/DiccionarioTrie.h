// core/DiccionarioTrie.h
// VERSIÓN OPTIMIZADA: trie (árbol de prefijos).
// Para encontrar un prefijo de m caracteres solo se bajan m niveles del árbol,
// SIN IMPORTAR cuántas palabras tenga el diccionario.
//   insertar         -> O(m)
//   contiene         -> O(m)
//   contarConPrefijo -> O(m)      (cada nodo guarda cuántas palabras pasan por él)
//   sugerir          -> O(m + k)  (k = nodos visitados con BFS hasta llenar el máximo)
// En cada nivel se busca el hijo en una lista ordenada de hermanos, que tiene
// pocos elementos (como mucho las ~30 letras posibles), así que es constante.
#pragma once
#include "Diccionario.h"
#include "NodoTrie.h"

class DiccionarioTrie : public Diccionario {
private:
    NodoTrie* raiz;
    int cantidadPalabras;
    int cantidadNodos;

    static NodoTrie* buscarHijo(const NodoTrie* padre, unsigned char byte);
    NodoTrie* obtenerOCrearHijo(NodoTrie* padre, unsigned char byte);
    const NodoTrie* buscarNodo(const std::string& clave) const;   // nullptr si no existe
    static void liberar(NodoTrie* nodo);

public:
    DiccionarioTrie();
    ~DiccionarioTrie() override;

    DiccionarioTrie(const DiccionarioTrie&) = delete;
    DiccionarioTrie& operator=(const DiccionarioTrie&) = delete;

    bool insertar(const std::string& palabra) override;
    bool contiene(const std::string& palabra) const override;
    int contarConPrefijo(const std::string& prefijo) const override;
    void sugerir(const std::string& prefijo, int maximo, ListaPalabras& salida) const override;
    int tamano() const override;
    const char* nombreVersion() const override;

    int nodos() const;
};

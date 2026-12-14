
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
    const NodoTrie* buscarNodo(const std::string& clave) const;   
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

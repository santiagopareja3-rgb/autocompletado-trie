// core/DiccionarioLista.h
// VERSIÓN INICIAL: todas las palabras en una lista enlazada.
// Para responder cualquier consulta hay que revisar las n palabras,
// comparando hasta m caracteres en cada una:
//   insertar         -> O(1)   (al final, con puntero 'ultimo')
//   contiene         -> O(n·m)
//   contarConPrefijo -> O(n·m)
//   sugerir          -> O(n·m) en el peor caso
// Nota: no revisa duplicados al insertar (costaría O(n) por cada palabra).
#pragma once
#include "Diccionario.h"

class DiccionarioLista : public Diccionario {
private:
    struct Nodo {
        std::string original;   // como se muestra: "canción"
        std::string clave;      // como se compara: "cancion"
        Nodo* siguiente;
        Nodo(const std::string& o, const std::string& c) : original(o), clave(c), siguiente(nullptr) {}
    };
    Nodo* primero;
    Nodo* ultimo;
    int cantidad;

public:
    DiccionarioLista();
    ~DiccionarioLista() override;

    DiccionarioLista(const DiccionarioLista&) = delete;
    DiccionarioLista& operator=(const DiccionarioLista&) = delete;

    bool insertar(const std::string& palabra) override;
    bool contiene(const std::string& palabra) const override;
    int contarConPrefijo(const std::string& prefijo) const override;
    void sugerir(const std::string& prefijo, int maximo, ListaPalabras& salida) const override;
    int tamano() const override;
    const char* nombreVersion() const override;
};

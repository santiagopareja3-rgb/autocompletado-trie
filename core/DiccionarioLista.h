
#pragma once
#include "Diccionario.h"

class DiccionarioLista : public Diccionario {
private:
    struct Nodo {
        std::string original;   
        std::string clave;      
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

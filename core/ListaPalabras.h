
#pragma once
#include <string>

class ListaPalabras {
public:
    struct Nodo {
        std::string palabra;
        Nodo* siguiente;
        explicit Nodo(const std::string& p) : palabra(p), siguiente(nullptr) {}
    };

private:
    Nodo* primero;
    Nodo* ultimo;
    int cantidad;

public:
    ListaPalabras();
    ~ListaPalabras();

   
    ListaPalabras(const ListaPalabras&) = delete;
    ListaPalabras& operator=(const ListaPalabras&) = delete;

    void agregar(const std::string& palabra);
    bool contiene(const std::string& palabra) const;
    void vaciar();
    bool estaVacia() const;
    int tamano() const;

    
    const Nodo* inicio() const;
};

// core/ListaPalabras.h
// Lista simplemente enlazada de palabras, con puntero al último nodo.
// Se usa para:
//   - devolver las SUGERENCIAS del autocompletado;
//   - guardar, dentro del trie, las palabras que comparten la misma clave
//     (por ejemplo "papa" y "papá" tienen la misma clave "papa").
//
//   agregar  -> O(1): gracias al puntero 'ultimo'
//   contiene -> O(n): búsqueda secuencial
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

    // Se prohíbe copiar: dos listas compartirían los mismos nodos (doble delete).
    ListaPalabras(const ListaPalabras&) = delete;
    ListaPalabras& operator=(const ListaPalabras&) = delete;

    void agregar(const std::string& palabra);
    bool contiene(const std::string& palabra) const;
    void vaciar();
    bool estaVacia() const;
    int tamano() const;

    // Para recorrer desde afuera, solo lectura:
    //   for (const ListaPalabras::Nodo* n = lista.inicio(); n != nullptr; n = n->siguiente)
    const Nodo* inicio() const;
};

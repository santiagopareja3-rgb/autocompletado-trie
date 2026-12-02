// core/Diccionario.h
// Interfaz (clase abstracta) del diccionario. Hay DOS implementaciones:
//   - DiccionarioLista -> versión inicial: recorre TODAS las palabras, O(n·m)
//   - DiccionarioTrie  -> versión optimizada: árbol de prefijos, O(m)
// (n = palabras del diccionario, m = longitud del prefijo)
// Gracias a la interfaz, el servicio y el benchmark usan cualquiera de las dos
// sin cambiar su código (polimorfismo).
#pragma once
#include <string>
#include "ListaPalabras.h"

class Diccionario {
public:
    virtual ~Diccionario() {}

    // Agrega una palabra (UTF-8, en minúsculas). false si no se agregó.
    virtual bool insertar(const std::string& palabra) = 0;
    // true si existe una palabra con esa clave ("cancion" encuentra "canción").
    virtual bool contiene(const std::string& palabra) const = 0;
    // Cuántas palabras empiezan con el prefijo.
    virtual int contarConPrefijo(const std::string& prefijo) const = 0;
    // Agrega a 'salida' hasta 'maximo' palabras que empiezan con el prefijo.
    virtual void sugerir(const std::string& prefijo, int maximo, ListaPalabras& salida) const = 0;
    virtual int tamano() const = 0;
    virtual const char* nombreVersion() const = 0;
};

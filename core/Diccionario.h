
#pragma once
#include <string>
#include "ListaPalabras.h"

class Diccionario {
public:
    virtual ~Diccionario() {}

    
    virtual bool insertar(const std::string& palabra) = 0;
   
    virtual bool contiene(const std::string& palabra) const = 0;
    
    virtual int contarConPrefijo(const std::string& prefijo) const = 0;
    
    virtual void sugerir(const std::string& prefijo, int maximo, ListaPalabras& salida) const = 0;
    virtual int tamano() const = 0;
    virtual const char* nombreVersion() const = 0;
};

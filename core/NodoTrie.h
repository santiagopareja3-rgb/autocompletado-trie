
#pragma once
#include "ListaPalabras.h"

struct NodoTrie {
    unsigned char byte;        
    int palabrasDebajo;          
    ListaPalabras* palabras;     
    NodoTrie* primerHijo;       
    NodoTrie* siguienteHermano;  

    explicit NodoTrie(unsigned char b)
        : byte(b), palabrasDebajo(0), palabras(nullptr),
          primerHijo(nullptr), siguienteHermano(nullptr) {}
};

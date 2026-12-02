// core/NodoTrie.h
// Nodo del trie (árbol de prefijos).
//
// Cada nodo representa UN BYTE de la clave. El camino desde la raíz hasta un
// nodo forma un prefijo; por ejemplo raíz -> 'c' -> 'a' -> 's' representa "cas".
//
// ¿Por qué los hijos son una LISTA ENLAZADA de hermanos y no un arreglo hijos[26]?
//   1) El español tiene ñ, y en UTF-8 la ñ ocupa 2 bytes: un arreglo de 26 no alcanza.
//   2) Un arreglo de 26 punteros por nodo desperdicia memoria: la mayoría de nodos
//      tiene 1 o 2 hijos. Con la lista cada nodo guarda solo los hijos que existen.
//   Los hermanos se mantienen ORDENADOS por byte, así las sugerencias salen en orden.
#pragma once
#include "ListaPalabras.h"

struct NodoTrie {
    unsigned char byte;          // byte que representa este nodo
    int palabrasDebajo;          // cuántas palabras tienen este prefijo -> contar en O(m)
    ListaPalabras* palabras;     // != nullptr si aquí TERMINA al menos una palabra
    NodoTrie* primerHijo;        // primer hijo (el de byte menor)
    NodoTrie* siguienteHermano;  // siguiente hermano (byte mayor)

    explicit NodoTrie(unsigned char b)
        : byte(b), palabrasDebajo(0), palabras(nullptr),
          primerHijo(nullptr), siguienteHermano(nullptr) {}
};

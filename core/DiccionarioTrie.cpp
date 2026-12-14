
#include "DiccionarioTrie.h"
#include "ColaNodosTrie.h"
#include "Texto.h"

DiccionarioTrie::DiccionarioTrie() : raiz(nullptr), cantidadPalabras(0), cantidadNodos(1) {
    raiz = new NodoTrie(0);   
}

DiccionarioTrie::~DiccionarioTrie() {
    liberar(raiz);
}


void DiccionarioTrie::liberar(NodoTrie* nodo) {
    while (nodo != nullptr) {
        NodoTrie* hermano = nodo->siguienteHermano;
        liberar(nodo->primerHijo);
        delete nodo->palabras;   
        delete nodo;
        nodo = hermano;
    }
}


NodoTrie* DiccionarioTrie::buscarHijo(const NodoTrie* padre, unsigned char byte) {
    NodoTrie* actual = padre->primerHijo;
    while (actual != nullptr && actual->byte < byte) {
        actual = actual->siguienteHermano;
    }
    return (actual != nullptr && actual->byte == byte) ? actual : nullptr;
}


NodoTrie* DiccionarioTrie::obtenerOCrearHijo(NodoTrie* padre, unsigned char byte) {
    NodoTrie* anterior = nullptr;
    NodoTrie* actual = padre->primerHijo;
    while (actual != nullptr && actual->byte < byte) {
        anterior = actual;
        actual = actual->siguienteHermano;
    }
    if (actual != nullptr && actual->byte == byte) return actual;   

    NodoTrie* nuevo = new NodoTrie(byte);
    nuevo->siguienteHermano = actual;
    if (anterior == nullptr) {
        padre->primerHijo = nuevo;          
    } else {
        anterior->siguienteHermano = nuevo; 
    }
    cantidadNodos++;
    return nuevo;
}


const NodoTrie* DiccionarioTrie::buscarNodo(const std::string& clave) const {
    const NodoTrie* actual = raiz;
    for (size_t i = 0; i < clave.size() && actual != nullptr; i++) {
        actual = buscarHijo(actual, static_cast<unsigned char>(clave[i]));
    }
    return actual;
}


bool DiccionarioTrie::insertar(const std::string& palabra) {
    std::string clave = normalizarClave(palabra);
    if (clave.empty()) return false;

    
    NodoTrie* actual = raiz;
    for (size_t i = 0; i < clave.size(); i++) {
        actual = obtenerOCrearHijo(actual, static_cast<unsigned char>(clave[i]));
    }

   
    if (actual->palabras == nullptr) {
        actual->palabras = new ListaPalabras();
    } else if (actual->palabras->contiene(palabra)) {
        return false;
    }
    actual->palabras->agregar(palabra);

    
    actual = raiz;
    actual->palabrasDebajo++;
    for (size_t i = 0; i < clave.size(); i++) {
        actual = buscarHijo(actual, static_cast<unsigned char>(clave[i]));
        actual->palabrasDebajo++;
    }
    cantidadPalabras++;
    return true;
}


bool DiccionarioTrie::contiene(const std::string& palabra) const {
    const NodoTrie* nodo = buscarNodo(normalizarClave(palabra));
    return nodo != nullptr && nodo->palabras != nullptr;
}


int DiccionarioTrie::contarConPrefijo(const std::string& prefijo) const {
    const NodoTrie* nodo = buscarNodo(normalizarClave(prefijo));
    return nodo == nullptr ? 0 : nodo->palabrasDebajo;
}


void DiccionarioTrie::sugerir(const std::string& prefijo, int maximo, ListaPalabras& salida) const {
    const NodoTrie* inicio = buscarNodo(normalizarClave(prefijo));
    if (inicio == nullptr) return;

    ColaNodosTrie cola;
    cola.encolar(inicio);
    while (!cola.estaVacia() && salida.tamano() < maximo) {
        const NodoTrie* actual = cola.desencolar();

        
        if (actual->palabras != nullptr) {
            for (const ListaPalabras::Nodo* p = actual->palabras->inicio();
                 p != nullptr && salida.tamano() < maximo; p = p->siguiente) {
                salida.agregar(p->palabra);
            }
        }
        
        for (const NodoTrie* hijo = actual->primerHijo; hijo != nullptr;
             hijo = hijo->siguienteHermano) {
            cola.encolar(hijo);
        }
    }
    
}

int DiccionarioTrie::tamano() const { return cantidadPalabras; }

int DiccionarioTrie::nodos() const { return cantidadNodos; }

const char* DiccionarioTrie::nombreVersion() const {
    return "Version optimizada: trie, O(m)";
}

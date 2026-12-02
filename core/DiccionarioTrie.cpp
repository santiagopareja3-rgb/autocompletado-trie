// core/DiccionarioTrie.cpp
#include "DiccionarioTrie.h"
#include "ColaNodosTrie.h"
#include "Texto.h"

DiccionarioTrie::DiccionarioTrie() : raiz(nullptr), cantidadPalabras(0), cantidadNodos(1) {
    raiz = new NodoTrie(0);   // la raíz no representa ningún byte (prefijo vacío)
}

DiccionarioTrie::~DiccionarioTrie() {
    liberar(raiz);
}

// Libera un nodo, todos sus descendientes y todos sus hermanos.
// Baja por los hijos con recursión (profundidad = largo de la palabra más larga)
// y avanza por los hermanos con un ciclo.
void DiccionarioTrie::liberar(NodoTrie* nodo) {
    while (nodo != nullptr) {
        NodoTrie* hermano = nodo->siguienteHermano;
        liberar(nodo->primerHijo);
        delete nodo->palabras;   // delete de nullptr no hace nada
        delete nodo;
        nodo = hermano;
    }
}

// Busca entre los hijos (lista ordenada) el que tenga ese byte.
NodoTrie* DiccionarioTrie::buscarHijo(const NodoTrie* padre, unsigned char byte) {
    NodoTrie* actual = padre->primerHijo;
    while (actual != nullptr && actual->byte < byte) {
        actual = actual->siguienteHermano;
    }
    return (actual != nullptr && actual->byte == byte) ? actual : nullptr;
}

// Igual que buscarHijo, pero si no existe lo crea en su posición ordenada.
NodoTrie* DiccionarioTrie::obtenerOCrearHijo(NodoTrie* padre, unsigned char byte) {
    NodoTrie* anterior = nullptr;
    NodoTrie* actual = padre->primerHijo;
    while (actual != nullptr && actual->byte < byte) {
        anterior = actual;
        actual = actual->siguienteHermano;
    }
    if (actual != nullptr && actual->byte == byte) return actual;   // ya existía

    NodoTrie* nuevo = new NodoTrie(byte);
    nuevo->siguienteHermano = actual;
    if (anterior == nullptr) {
        padre->primerHijo = nuevo;          // queda de primero
    } else {
        anterior->siguienteHermano = nuevo; // queda entre 'anterior' y 'actual'
    }
    cantidadNodos++;
    return nuevo;
}

// Baja por el árbol siguiendo los bytes de la clave: O(m).
const NodoTrie* DiccionarioTrie::buscarNodo(const std::string& clave) const {
    const NodoTrie* actual = raiz;
    for (size_t i = 0; i < clave.size() && actual != nullptr; i++) {
        actual = buscarHijo(actual, static_cast<unsigned char>(clave[i]));
    }
    return actual;
}

// O(m)
bool DiccionarioTrie::insertar(const std::string& palabra) {
    std::string clave = normalizarClave(palabra);
    if (clave.empty()) return false;

    // 1) Bajar por el árbol creando los nodos que falten.
    NodoTrie* actual = raiz;
    for (size_t i = 0; i < clave.size(); i++) {
        actual = obtenerOCrearHijo(actual, static_cast<unsigned char>(clave[i]));
    }

    // 2) Marcar el final de la palabra. Si ya estaba exactamente igual, no se repite.
    if (actual->palabras == nullptr) {
        actual->palabras = new ListaPalabras();
    } else if (actual->palabras->contiene(palabra)) {
        return false;
    }
    actual->palabras->agregar(palabra);

    // 3) Sumar 1 al contador de cada nodo del camino (incluida la raíz).
    //    Así contarConPrefijo solo tiene que leer el contador: O(m).
    actual = raiz;
    actual->palabrasDebajo++;
    for (size_t i = 0; i < clave.size(); i++) {
        actual = buscarHijo(actual, static_cast<unsigned char>(clave[i]));
        actual->palabrasDebajo++;
    }
    cantidadPalabras++;
    return true;
}

// O(m)
bool DiccionarioTrie::contiene(const std::string& palabra) const {
    const NodoTrie* nodo = buscarNodo(normalizarClave(palabra));
    return nodo != nullptr && nodo->palabras != nullptr;
}

// O(m): llegar al nodo del prefijo y leer su contador.
int DiccionarioTrie::contarConPrefijo(const std::string& prefijo) const {
    const NodoTrie* nodo = buscarNodo(normalizarClave(prefijo));
    return nodo == nullptr ? 0 : nodo->palabrasDebajo;
}

// O(m + k): llegar al nodo del prefijo y recorrer su subárbol por NIVELES (BFS)
// con una cola. Por niveles = primero las palabras más cortas.
// Se detiene apenas tiene 'maximo' sugerencias.
void DiccionarioTrie::sugerir(const std::string& prefijo, int maximo, ListaPalabras& salida) const {
    const NodoTrie* inicio = buscarNodo(normalizarClave(prefijo));
    if (inicio == nullptr) return;

    ColaNodosTrie cola;
    cola.encolar(inicio);
    while (!cola.estaVacia() && salida.tamano() < maximo) {
        const NodoTrie* actual = cola.desencolar();

        // ¿Aquí termina alguna palabra? -> es una sugerencia
        if (actual->palabras != nullptr) {
            for (const ListaPalabras::Nodo* p = actual->palabras->inicio();
                 p != nullptr && salida.tamano() < maximo; p = p->siguiente) {
                salida.agregar(p->palabra);
            }
        }
        // Encolar los hijos (en orden) para visitarlos en el siguiente nivel
        for (const NodoTrie* hijo = actual->primerHijo; hijo != nullptr;
             hijo = hijo->siguienteHermano) {
            cola.encolar(hijo);
        }
    }
    // Al salir, el destructor de 'cola' libera lo que haya quedado en ella.
}

int DiccionarioTrie::tamano() const { return cantidadPalabras; }

int DiccionarioTrie::nodos() const { return cantidadNodos; }

const char* DiccionarioTrie::nombreVersion() const {
    return "Version optimizada: trie, O(m)";
}

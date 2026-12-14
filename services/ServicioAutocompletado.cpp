
#include "ServicioAutocompletado.h"
#include <fstream>
#include "../core/DiccionarioLista.h"
#include "../core/Texto.h"

ServicioAutocompletado::ServicioAutocompletado(bool usarTrie) : diccionario(nullptr), trie(nullptr) {
    if (usarTrie) {
        trie = new DiccionarioTrie();
        diccionario = trie;
    } else {
        diccionario = new DiccionarioLista();
    }
}

ServicioAutocompletado::~ServicioAutocompletado() {
   
    delete diccionario;
}

std::string ServicioAutocompletado::buscarArchivoDiccionario() {
    
    const char* candidatos[] = {
        "datos/diccionario_es.txt",
        "../datos/diccionario_es.txt",
        "../../datos/diccionario_es.txt",
        "../../../datos/diccionario_es.txt",
        "../../../../datos/diccionario_es.txt",
    };
    for (const char* ruta : candidatos) {
        std::ifstream prueba(ruta);
        if (prueba) return ruta;
    }
    return "";
}

int ServicioAutocompletado::cargarArchivo(const std::string& ruta) {
    std::ifstream archivo(ruta);
    if (!archivo) return -1;

    int cargadas = 0;
    std::string linea;
    bool primeraLinea = true;
    while (std::getline(archivo, linea)) {
       
        if (primeraLinea && linea.size() >= 3 && linea.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            linea = linea.substr(3);
        }
        primeraLinea = false;

        std::string palabra = aMinusculas(recortar(linea));
        if (esPalabraValida(palabra) && diccionario->insertar(palabra)) {
            cargadas++;
        }
    }
    return cargadas;
}

int ServicioAutocompletado::contarConPrefijo(const std::string& prefijo) const {
    return diccionario->contarConPrefijo(prefijo);
}

void ServicioAutocompletado::sugerir(const std::string& prefijo, int maximo, ListaPalabras& salida) const {
    diccionario->sugerir(prefijo, maximo, salida);
}

bool ServicioAutocompletado::existePalabra(const std::string& palabra) const {
    return diccionario->contiene(palabra);
}

ResultadoAgregar ServicioAutocompletado::agregarPalabra(const std::string& palabra) {
    std::string limpia = aMinusculas(recortar(palabra));
    if (!esPalabraValida(limpia)) return ResultadoAgregar::Invalida;
    if (diccionario->contiene(limpia)) return ResultadoAgregar::YaExiste;
    diccionario->insertar(limpia);
    return ResultadoAgregar::Agregada;
}

int ServicioAutocompletado::totalPalabras() const { return diccionario->tamano(); }

bool ServicioAutocompletado::usaTrie() const { return trie != nullptr; }

int ServicioAutocompletado::nodosTrie() const { return trie != nullptr ? trie->nodos() : 0; }

const char* ServicioAutocompletado::nombreVersion() const { return diccionario->nombreVersion(); }

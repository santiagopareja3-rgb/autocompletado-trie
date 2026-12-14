
#include "Benchmark.h"
#include <chrono>
#include <fstream>
#include <iomanip>
#include <random>
#include <sstream>
#include <utility>
#include "../core/DiccionarioLista.h"
#include "../core/DiccionarioTrie.h"
#include "../core/ListaPalabras.h"
#include "../core/Texto.h"


static double medirConsultas(const Diccionario& d, const std::string* prefijos,
                             const std::string* exactas, int consultas, int* respuestas) {
    auto inicio = std::chrono::steady_clock::now();
    for (int i = 0; i < consultas; i++) {
        respuestas[2 * i] = d.contarConPrefijo(prefijos[i]);
        respuestas[2 * i + 1] = d.contiene(exactas[i]) ? 1 : 0;
    }
    auto fin = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(fin - inicio).count();
}

Benchmark::Benchmark() : palabras(nullptr), total(0) {}

Benchmark::~Benchmark() {
    delete[] palabras;
}

int Benchmark::prepararPalabras(const std::string& ruta, unsigned int semilla) {
    std::ifstream archivo(ruta);
    if (!archivo) return 0;

    
    ListaPalabras leidas;
    std::string linea;
    while (std::getline(archivo, linea)) {
        std::string palabra = aMinusculas(recortar(linea));
        if (esPalabraValida(palabra)) leidas.agregar(palabra);
    }

   
    delete[] palabras;
    total = leidas.tamano();
    palabras = new std::string[total];
    int i = 0;
    for (const ListaPalabras::Nodo* n = leidas.inicio(); n != nullptr; n = n->siguiente) {
        palabras[i++] = n->palabra;
    }

    
    std::mt19937 generador(semilla);
    for (int k = total - 1; k > 0; k--) {
        std::uniform_int_distribution<int> posicion(0, k);
        std::swap(palabras[k], palabras[posicion(generador)]);
    }
    return total;
}

int Benchmark::palabrasDisponibles() const { return total; }

ResultadoBenchmark Benchmark::medirTamano(int n, int consultas, unsigned int semilla) const {
    ResultadoBenchmark r;
    r.n = (n < total) ? n : total;
    r.msLista = 0;
    r.msTrie = 0;
    r.mismosResultados = false;
    if (r.n <= 0 || consultas <= 0) return r;

    
    DiccionarioLista lista;
    DiccionarioTrie trie;
    for (int i = 0; i < r.n; i++) {
        lista.insertar(palabras[i]);
        trie.insertar(palabras[i]);
    }

    
    std::mt19937 generador(semilla);
    std::uniform_int_distribution<int> cualPalabra(0, r.n - 1);
    std::uniform_int_distribution<int> largoPrefijo(1, 4);
    std::string* prefijos = new std::string[consultas];
    std::string* exactas = new std::string[consultas];
    for (int i = 0; i < consultas; i++) {
        std::string clave = normalizarClave(palabras[cualPalabra(generador)]);
        size_t largo = static_cast<size_t>(largoPrefijo(generador));
        prefijos[i] = clave.substr(0, largo < clave.size() ? largo : clave.size());
        exactas[i] = palabras[cualPalabra(generador)];
        if (i % 2 == 1) exactas[i] += "x";  
    }

    int* respuestasLista = new int[consultas * 2];
    int* respuestasTrie = new int[consultas * 2];

   
    r.msLista = medirConsultas(lista, prefijos, exactas, consultas, respuestasLista);
    r.msTrie = medirConsultas(trie, prefijos, exactas, consultas, respuestasTrie);

    
    r.mismosResultados = true;
    for (int i = 0; i < consultas * 2; i++) {
        if (respuestasLista[i] != respuestasTrie[i]) {
            r.mismosResultados = false;
            break;
        }
    }

    delete[] prefijos;
    delete[] exactas;
    delete[] respuestasLista;
    delete[] respuestasTrie;
    return r;
}


static std::string numeroConComa(double valor) {
    std::ostringstream texto;
    texto << std::fixed << std::setprecision(3) << valor;
    std::string s = texto.str();
    for (char& c : s) {
        if (c == '.') c = ',';
    }
    return s;
}

bool guardarCSV(const ResultadoBenchmark* resultados, int cantidad, const std::string& ruta) {
    std::ofstream archivo(ruta);
    if (!archivo) return false;
    archivo << "n;lista_ms;trie_ms;veces_mas_rapido\n";
    for (int i = 0; i < cantidad; i++) {
        const ResultadoBenchmark& r = resultados[i];
        double factor = r.msTrie > 0 ? r.msLista / r.msTrie : 0;
        archivo << r.n << ";" << numeroConComa(r.msLista) << ";"
                << numeroConComa(r.msTrie) << ";" << numeroConComa(factor) << "\n";
    }
    return true;
}

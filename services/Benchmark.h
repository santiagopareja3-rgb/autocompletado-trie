// services/Benchmark.h
// Mide con std::chrono las dos versiones con las MISMAS palabras y las MISMAS
// consultas, para varios tamaños de diccionario (n).
// Por cada tamaño se hacen 'consultas' búsquedas de prefijo + 'consultas'
// búsquedas de palabra exacta.
//   Versión inicial (lista): cada consulta es O(n·m) -> el tiempo crece con n
//   Versión optimizada (trie): cada consulta es O(m) -> el tiempo casi no cambia
#pragma once
#include <string>

struct ResultadoBenchmark {
    int n;                  // palabras en el diccionario
    double msLista;         // milisegundos de las consultas, versión inicial
    double msTrie;          // milisegundos de las consultas, versión optimizada
    bool mismosResultados;  // true si las dos respondieron exactamente lo mismo
};

class Benchmark {
private:
    std::string* palabras;   // todas las palabras del archivo, en orden aleatorio
    int total;

public:
    Benchmark();
    ~Benchmark();

    Benchmark(const Benchmark&) = delete;
    Benchmark& operator=(const Benchmark&) = delete;

    // Lee el archivo y baraja las palabras con una semilla fija (experimento repetible).
    // Devuelve cuántas palabras leyó (0 si no pudo abrirlo).
    int prepararPalabras(const std::string& ruta, unsigned int semilla);
    int palabrasDisponibles() const;

    // Arma los dos diccionarios con las primeras n palabras y mide las consultas.
    ResultadoBenchmark medirTamano(int n, int consultas, unsigned int semilla) const;
};

// Guarda los resultados en un CSV (para hacer la gráfica del informe en Excel).
bool guardarCSV(const ResultadoBenchmark* resultados, int cantidad, const std::string& ruta);


#pragma once
#include <string>

struct ResultadoBenchmark {
    int n;                  
    double msLista;         
    double msTrie;          
    bool mismosResultados;  
};

class Benchmark {
private:
    std::string* palabras;   
    int total;

public:
    Benchmark();
    ~Benchmark();

    Benchmark(const Benchmark&) = delete;
    Benchmark& operator=(const Benchmark&) = delete;

    
    int prepararPalabras(const std::string& ruta, unsigned int semilla);
    int palabrasDisponibles() const;

    
    ResultadoBenchmark medirTamano(int n, int consultas, unsigned int semilla) const;
};


bool guardarCSV(const ResultadoBenchmark* resultados, int cantidad, const std::string& ruta);

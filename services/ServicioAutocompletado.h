
#pragma once
#include <string>
#include "../core/Diccionario.h"
#include "../core/DiccionarioTrie.h"

enum class ResultadoAgregar { Agregada, YaExiste, Invalida };

class ServicioAutocompletado {
private:
    Diccionario* diccionario;  
    DiccionarioTrie* trie;      
public:
    explicit ServicioAutocompletado(bool usarTrie);
    ~ServicioAutocompletado();

    ServicioAutocompletado(const ServicioAutocompletado&) = delete;
    ServicioAutocompletado& operator=(const ServicioAutocompletado&) = delete;

    
    static std::string buscarArchivoDiccionario();

    
    int cargarArchivo(const std::string& ruta);

    int contarConPrefijo(const std::string& prefijo) const;
    void sugerir(const std::string& prefijo, int maximo, ListaPalabras& salida) const;
    bool existePalabra(const std::string& palabra) const;
    ResultadoAgregar agregarPalabra(const std::string& palabra);

    int totalPalabras() const;
    bool usaTrie() const;
    int nodosTrie() const;   
    const char* nombreVersion() const;
};

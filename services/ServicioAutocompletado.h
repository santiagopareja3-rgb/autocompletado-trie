// services/ServicioAutocompletado.h
// Lógica de la aplicación: carga el diccionario desde el archivo y atiende
// las consultas usando la versión elegida (lista o trie).
// No imprime nada ni lee del teclado: eso lo hace la capa /ui.
#pragma once
#include <string>
#include "../core/Diccionario.h"
#include "../core/DiccionarioTrie.h"

enum class ResultadoAgregar { Agregada, YaExiste, Invalida };

class ServicioAutocompletado {
private:
    Diccionario* diccionario;   // apunta a un DiccionarioLista o a un DiccionarioTrie
    DiccionarioTrie* trie;      // el mismo objeto si es trie (para estadísticas); si no, nullptr

public:
    explicit ServicioAutocompletado(bool usarTrie);
    ~ServicioAutocompletado();

    ServicioAutocompletado(const ServicioAutocompletado&) = delete;
    ServicioAutocompletado& operator=(const ServicioAutocompletado&) = delete;

    // Busca datos/diccionario_es.txt subiendo carpetas desde donde se ejecuta.
    // Devuelve "" si no lo encuentra.
    static std::string buscarArchivoDiccionario();

    // Lee el archivo (una palabra por línea, UTF-8) y lo inserta en el diccionario.
    // Devuelve cuántas palabras se cargaron, o -1 si no se pudo abrir.
    int cargarArchivo(const std::string& ruta);

    int contarConPrefijo(const std::string& prefijo) const;
    void sugerir(const std::string& prefijo, int maximo, ListaPalabras& salida) const;
    bool existePalabra(const std::string& palabra) const;
    ResultadoAgregar agregarPalabra(const std::string& palabra);

    int totalPalabras() const;
    bool usaTrie() const;
    int nodosTrie() const;   // 0 si la versión es lista
    const char* nombreVersion() const;
};

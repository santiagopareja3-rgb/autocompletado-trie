// ui/Menu.h
// Capa de interfaz: SOLO lee del teclado y muestra en pantalla.
// Toda la lógica la delega en ServicioAutocompletado (services).
#pragma once
#include <string>
#include "../services/ServicioAutocompletado.h"

class Menu {
private:
    ServicioAutocompletado& servicio;
    std::string rutaDiccionario;

    void opcionAutocompletar() const;
    void opcionBuscarExacta() const;
    void opcionAgregar();
    void opcionEstadisticas() const;
    void opcionBenchmark() const;

public:
    explicit Menu(ServicioAutocompletado& s);

    // Busca y carga el diccionario. false si no se pudo.
    bool cargarDiccionario();
    void ejecutar();

    // Prepara la consola de Windows para mostrar tildes y ñ.
    static void configurarConsola();
    // Se pregunta antes de crear el servicio: true = trie, false = lista.
    static bool preguntarUsarTrie();
};

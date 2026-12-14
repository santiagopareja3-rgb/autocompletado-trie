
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

    
    bool cargarDiccionario();
    void ejecutar();

    
    static void configurarConsola();
    
    static bool preguntarUsarTrie();
};

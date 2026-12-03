// main.cpp
// Punto de entrada. Crea el servicio, carga el diccionario, lanza el menú y,
// al final, verifica fugas de memoria con _CrtDumpMemoryLeaks
// (compilador de Microsoft, modo Debug).

#if defined(_MSC_VER) && defined(_DEBUG)
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
#endif

#include <iostream>
#include "services/ServicioAutocompletado.h"
#include "ui/Menu.h"

int main() {
#if defined(_MSC_VER) && defined(_DEBUG)
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF);   // activa el seguimiento de memoria
#endif
    Menu::configurarConsola();

    {   // Bloque propio: al cerrar la llave se destruyen 'servicio' y 'menu'
        // y se libera toda su memoria ANTES de revisar fugas.
        bool usarTrie = Menu::preguntarUsarTrie();
        ServicioAutocompletado servicio(usarTrie);
        Menu menu(servicio);
        if (menu.cargarDiccionario()) {
            menu.ejecutar();
        }
    }

#if defined(_MSC_VER) && defined(_DEBUG)
    if (_CrtDumpMemoryLeaks()) {
        std::cout << "\n[Memoria] Se detectaron fugas: ver la ventana 'Salida' de Visual Studio.\n";
    } else {
        std::cout << "\n[Memoria] _CrtDumpMemoryLeaks: 0 fugas detectadas.\n";
    }
#endif
    return 0;
}

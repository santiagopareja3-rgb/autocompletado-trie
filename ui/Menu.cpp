// ui/Menu.cpp
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include "Menu.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include "../core/ListaPalabras.h"
#include "../core/Texto.h"
#include "../services/Benchmark.h"

using std::cout;
using std::string;

// ---------- Funciones auxiliares (solo visibles en este archivo) ----------
namespace {

const int MAX_SUGERENCIAS = 10;

// Lee una línea del teclado y la deja en UTF-8.
string leerLinea(const string& mensaje) {
    cout << mensaje;
    string linea;
    if (!std::getline(std::cin, linea)) return "";
    return asegurarUtf8(recortar(linea));
}

// Lee un entero entre minimo y maximo; repite hasta que sea válido.
int leerEntero(const string& mensaje, int minimo, int maximo) {
    while (true) {
        cout << mensaje;
        string linea;
        if (!std::getline(std::cin, linea)) return minimo;   // fin de la entrada
        linea = recortar(linea);
        try {
            size_t usados = 0;
            int valor = std::stoi(linea, &usados);
            if (usados == linea.size() && valor >= minimo && valor <= maximo) return valor;
        } catch (...) {
            // no era un número: se vuelve a pedir
        }
        cout << "  Valor invalido. Escriba un numero entre " << minimo << " y " << maximo << ".\n";
    }
}

void pausar() {
    cout << "\nPresione Enter para continuar...";
    string basura;
    std::getline(std::cin, basura);
}

}  // namespace

// ---------- Menú ----------
Menu::Menu(ServicioAutocompletado& s) : servicio(s) {}

void Menu::configurarConsola() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // mostrar en UTF-8 (tildes y ñ)
    SetConsoleCP(1252);            // leer en Windows-1252; asegurarUtf8() lo convierte
#endif
}

bool Menu::preguntarUsarTrie() {
    cout << "==============================================\n"
         << "        AUTOCOMPLETADO DE PALABRAS\n"
         << "==============================================\n"
         << "Version del diccionario:\n"
         << "  1. Optimizada (trie)               O(m)\n"
         << "  2. Inicial (lista enlazada)        O(n*m)\n";
    return leerEntero("Opcion: ", 1, 2) == 1;
}

bool Menu::cargarDiccionario() {
    rutaDiccionario = ServicioAutocompletado::buscarArchivoDiccionario();
    if (rutaDiccionario.empty()) {
        cout << "No se encontro datos/diccionario_es.txt.\n";
        rutaDiccionario = leerLinea("Escriba la ruta del archivo de palabras: ");
    }

    cout << "Cargando diccionario desde " << rutaDiccionario << " ...\n";
    auto inicio = std::chrono::steady_clock::now();
    int cargadas = servicio.cargarArchivo(rutaDiccionario);
    auto fin = std::chrono::steady_clock::now();

    if (cargadas < 0) {
        cout << "No se pudo abrir el archivo.\n";
        return false;
    }
    double ms = std::chrono::duration<double, std::milli>(fin - inicio).count();
    cout << cargadas << " palabras cargadas en " << std::fixed << std::setprecision(1)
         << ms << " ms.\n";
    cout.unsetf(std::ios::fixed);
    return true;
}

void Menu::ejecutar() {
    int opcion;
    do {
        cout << "\n----------------- MENU -----------------\n"
             << " [" << servicio.nombreVersion() << "]\n"
             << " 1. Autocompletar (escribir un prefijo)\n"
             << " 2. Buscar palabra exacta\n"
             << " 3. Agregar palabra nueva\n"
             << " 4. Estadisticas del diccionario\n"
             << " 5. Comparar versiones (benchmark)\n"
             << " 0. Salir\n";
        opcion = leerEntero("Opcion: ", 0, 5);

        switch (opcion) {
            case 1: opcionAutocompletar(); break;
            case 2: opcionBuscarExacta(); break;
            case 3: opcionAgregar(); break;
            case 4: opcionEstadisticas(); break;
            case 5: opcionBenchmark(); break;
            case 0: cout << "Saliendo...\n"; break;
        }
    } while (opcion != 0);
}

void Menu::opcionAutocompletar() const {
    cout << "\n-- Autocompletar (puede escribir sin tildes; Enter vacio para volver) --\n";
    while (true) {
        string prefijo = leerLinea("\nPrefijo: ");
        if (prefijo.empty()) break;

        auto inicio = std::chrono::steady_clock::now();
        int total = servicio.contarConPrefijo(prefijo);
        ListaPalabras sugerencias;
        servicio.sugerir(prefijo, MAX_SUGERENCIAS, sugerencias);
        auto fin = std::chrono::steady_clock::now();
        double us = std::chrono::duration<double, std::micro>(fin - inicio).count();

        cout << total << " palabra(s) empiezan con \"" << prefijo << "\""
             << "  (consulta: " << std::fixed << std::setprecision(0) << us << " microsegundos)\n";
        cout.unsetf(std::ios::fixed);

        int numero = 1;
        for (const ListaPalabras::Nodo* n = sugerencias.inicio(); n != nullptr; n = n->siguiente) {
            cout << "  " << std::setw(2) << numero++ << ". " << n->palabra << "\n";
        }
        if (total > sugerencias.tamano()) {
            cout << "  ... y " << (total - sugerencias.tamano()) << " mas.\n";
        }
    }
}

void Menu::opcionBuscarExacta() const {
    string palabra = leerLinea("\nPalabra a buscar: ");
    if (palabra.empty()) return;
    if (servicio.existePalabra(palabra)) {
        cout << "\"" << palabra << "\" SI esta en el diccionario.\n";
    } else {
        cout << "\"" << palabra << "\" NO esta en el diccionario.\n";
    }
}

void Menu::opcionAgregar() {
    string palabra = leerLinea("\nPalabra nueva (solo letras): ");
    switch (servicio.agregarPalabra(palabra)) {
        case ResultadoAgregar::Agregada:
            cout << "Palabra agregada. Ahora hay " << servicio.totalPalabras() << " palabras.\n";
            break;
        case ResultadoAgregar::YaExiste:
            cout << "Esa palabra ya esta en el diccionario.\n";
            break;
        case ResultadoAgregar::Invalida:
            cout << "Palabra invalida: use solo letras (a-z, tildes y n con virgulilla).\n";
            break;
    }
}

void Menu::opcionEstadisticas() const {
    cout << "\n-- Estadisticas --\n"
         << "Version: " << servicio.nombreVersion() << "\n"
         << "Palabras en el diccionario: " << servicio.totalPalabras() << "\n";
    if (servicio.usaTrie()) {
        int nodos = servicio.nodosTrie();
        double megas = nodos * static_cast<double>(sizeof(NodoTrie)) / (1024.0 * 1024.0);
        cout << "Nodos del trie: " << nodos << "\n"
             << "Memoria aproximada de los nodos: " << std::fixed << std::setprecision(1)
             << megas << " MB (" << sizeof(NodoTrie) << " bytes por nodo)\n";
        cout.unsetf(std::ios::fixed);
    }
}

void Menu::opcionBenchmark() const {
    const int tamanos[] = {1000, 5000, 10000, 25000, 50000};
    const int cantidad = sizeof(tamanos) / sizeof(tamanos[0]);
    const int consultas = 500;
    const unsigned int semilla = 2026;

    Benchmark benchmark;
    if (benchmark.prepararPalabras(rutaDiccionario, semilla) == 0) {
        cout << "No se pudo leer el diccionario para el benchmark.\n";
        return;
    }

    cout << "\n-- Benchmark: " << consultas << " busquedas de prefijo + " << consultas
         << " de palabra exacta --\n"
         << "   (en modo Debug los tiempos son mas altos; para el informe use Release)\n\n"
         << std::setw(7) << "n" << " | " << std::setw(12) << "Lista (ms)" << " | "
         << std::setw(10) << "Trie (ms)" << " | " << std::setw(10) << "Mejora"
         << " | Mismos resultados\n"
         << "--------+--------------+------------+------------+------------------\n";

    ResultadoBenchmark resultados[cantidad];
    for (int i = 0; i < cantidad; i++) {
        resultados[i] = benchmark.medirTamano(tamanos[i], consultas, semilla + i);
        const ResultadoBenchmark& r = resultados[i];
        double factor = r.msTrie > 0 ? r.msLista / r.msTrie : 0;
        cout << std::fixed << std::setprecision(3)
             << std::setw(7) << r.n << " | " << std::setw(12) << r.msLista << " | "
             << std::setw(10) << r.msTrie << " | " << std::setprecision(1)
             << std::setw(9) << factor << "x | " << (r.mismosResultados ? "Si" : "NO") << "\n";
    }
    cout.unsetf(std::ios::fixed);
    cout << std::setprecision(6);

    cout << "\nLa lista crece con n (O(n*m)): cada consulta revisa TODAS las palabras.\n"
         << "El trie casi no cambia porque solo depende del largo del prefijo (O(m)),\n"
         << "no de cuantas palabras haya.\n";

    if (guardarCSV(resultados, cantidad, "resultados_benchmark.csv")) {
        cout << "Resultados guardados en resultados_benchmark.csv\n";
    }
    pausar();
}

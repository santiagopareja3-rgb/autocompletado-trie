# Autocompletado de palabras

Trabajo final de Estructura de Datos (C++). El usuario escribe un prefijo y el sistema sugiere palabras de un diccionario de **54.029 palabras en español** que se carga desde un archivo (`datos/diccionario_es.txt`).

- Se puede escribir **sin tildes**: con "cancion" aparece "canción" y con "corazo" aparece "corazón".
- Las sugerencias salen de **la más corta a la más larga**.
- Muestra cuántas palabras empiezan con el prefijo y cuánto tardó la consulta.

**Ninguna estructura usa la STL**: el trie, las listas enlazadas y la cola están implementados por el equipo con `new`/`delete`.

## Estructuras y por qué cada una

| Estructura | Dónde | Por qué |
|---|---|---|
| **Trie** (árbol de prefijos) | `DiccionarioTrie` | Para llegar a un prefijo de m letras solo se bajan m niveles del árbol, sin importar cuántas palabras haya. Cada nodo guarda cuántas palabras pasan por él, así que contar es O(m). |
| **Lista enlazada** de hermanos | Hijos de cada `NodoTrie` | En vez de `hijos[26]`: el español tiene ñ (2 bytes en UTF-8) y la mayoría de nodos tienen 1 o 2 hijos, así que un arreglo de 26 desperdicia memoria. Los hermanos van ordenados para que las sugerencias salgan en orden. |
| **Lista enlazada** de palabras | `ListaPalabras` | Guarda las sugerencias encontradas y, en el trie, las palabras que comparten clave (por ejemplo "papa" y "papá"). También es la estructura de la **versión inicial** (`DiccionarioLista`). |
| **Cola** enlazada | `ColaNodosTrie` | Recorre el trie **por niveles (BFS)** al sugerir: primero salen las palabras más cortas, que es lo que espera quien está escribiendo. |

**Clave de búsqueda** (`core/Texto.cpp`): la palabra en minúsculas y sin tildes (la ñ se conserva). Se guarda la palabra original para mostrarla con sus tildes.

## Estructura de carpetas

```
core/       Estructuras de datos (no imprimen ni leen nada)
  Texto.*                  Minúsculas, quitar tildes, UTF-8
  ListaPalabras.*          Lista enlazada de palabras
  NodoTrie.h               Nodo del trie
  ColaNodosTrie.*          Cola para el recorrido BFS
  Diccionario.h            Interfaz abstracta
  DiccionarioLista.*       VERSIÓN INICIAL: lista enlazada, O(n·m)
  DiccionarioTrie.*        VERSIÓN OPTIMIZADA: trie, O(m)
services/   Lógica
  ServicioAutocompletado.* Carga el archivo y atiende consultas
  Benchmark.*              Mediciones con std::chrono y exportación a CSV
ui/         Interfaz de consola
  Menu.*                   Menú, lectura validada y presentación
datos/      diccionario_es.txt (una palabra por línea, UTF-8)
main.cpp    Punto de entrada y verificación de fugas
```

## Versión inicial vs. optimizada (Big-O)

n = palabras del diccionario, m = largo del prefijo o de la palabra, k = nodos visitados al sugerir.

| Operación | Lista enlazada (inicial) | Trie (optimizada) |
|---|---|---|
| Insertar palabra | O(1) | O(m) |
| Buscar palabra exacta | O(n·m) | O(m) |
| Contar palabras con un prefijo | O(n·m) | **O(m)** (lee el contador del nodo) |
| Sugerir hasta 10 palabras | O(n·m) en el peor caso | O(m + k) |
| Cargar el diccionario completo | O(n) | O(n·m) |

**El costo del trie:** construirlo es más lento y usa más memoria (unos 173.000 nodos de 32 bytes, ~5,3 MB). Ese costo se paga **una sola vez** al cargar el diccionario. A cambio, cada consulta deja de depender de n, y el autocompletado hace una consulta por cada letra que se escribe.

### Mediciones (opción 5 del menú)

Para cada tamaño n se arman los dos diccionarios con las mismas palabras (barajadas con semilla fija) y se ejecutan **500 búsquedas de prefijo + 500 búsquedas de palabra exacta**. El programa verifica que **las dos versiones den exactamente las mismas respuestas**.

Resultados de referencia (Release, g++ -O2):

| n | Lista (ms) | Trie (ms) | Mejora |
|---|---|---|---|
| 1.000 | 2,77 | 0,20 | 14× |
| 5.000 | 22,11 | 0,32 | 68× |
| 10.000 | 79,03 | 0,51 | 156× |
| 25.000 | 573,61 | 0,46 | 1.240× |
| 50.000 | 1.027,68 | 0,51 | 2.021× |

> Reemplazar con los tiempos medidos en su propio computador. Se guardan en `resultados_benchmark.csv`, que se abre en Excel para la gráfica.

**Interpretación:**
- **El trie se mantiene casi constante** (~0,2 a 0,5 ms) aunque el diccionario crezca 50 veces, porque cada consulta solo baja m niveles. Esto es O(m): no depende de n.
- **La lista crece con n**, porque cada consulta revisa todas las palabras (O(n·m)). De 1.000 a 50.000 palabras pasa de ~3 ms a ~1 s.
- **La lista crece incluso más rápido que n** a partir de ~10.000 palabras. Con listas grandes, los nodos quedan dispersos en memoria y ya no caben en la caché del procesador, así que cada salto de puntero es un acceso lento a RAM. El Big-O no lo muestra, pero en las mediciones se nota.

## Diagrama UML

Copiar el bloque en https://mermaid.live para exportarlo como imagen.

```mermaid
classDiagram
    class Diccionario {
        <<abstract>>
        +insertar(string palabra) bool
        +contiene(string palabra) bool
        +contarConPrefijo(string prefijo) int
        +sugerir(string prefijo, int maximo, ListaPalabras& salida)
        +tamano() int
        +nombreVersion() string
    }
    class DiccionarioLista {
        -Nodo* primero
        -Nodo* ultimo
        -int cantidad
    }
    class DiccionarioTrie {
        -NodoTrie* raiz
        -int cantidadPalabras
        -int cantidadNodos
        -buscarHijo(padre, byte) NodoTrie*
        -obtenerOCrearHijo(padre, byte) NodoTrie*
        -buscarNodo(string clave) NodoTrie*
        -liberar(NodoTrie* nodo)
        +nodos() int
    }
    class NodoTrie {
        +unsigned char byte
        +int palabrasDebajo
        +ListaPalabras* palabras
        +NodoTrie* primerHijo
        +NodoTrie* siguienteHermano
    }
    class ListaPalabras {
        -Nodo* primero
        -Nodo* ultimo
        -int cantidad
        +agregar(string palabra)
        +contiene(string palabra) bool
        +vaciar()
        +tamano() int
        +inicio() Nodo*
    }
    class ColaNodosTrie {
        -Nodo* frente
        -Nodo* final
        -int cantidad
        +encolar(NodoTrie* nodo)
        +desencolar() NodoTrie*
        +estaVacia() bool
    }
    class ServicioAutocompletado {
        -Diccionario* diccionario
        -DiccionarioTrie* trie
        +buscarArchivoDiccionario() string$
        +cargarArchivo(string ruta) int
        +contarConPrefijo(string prefijo) int
        +sugerir(string prefijo, int maximo, ListaPalabras& salida)
        +existePalabra(string palabra) bool
        +agregarPalabra(string palabra) ResultadoAgregar
    }
    class Benchmark {
        -string* palabras
        -int total
        +prepararPalabras(string ruta, semilla) int
        +medirTamano(int n, int consultas, semilla) ResultadoBenchmark
    }
    class Menu {
        -ServicioAutocompletado& servicio
        -string rutaDiccionario
        +cargarDiccionario() bool
        +ejecutar()
        +configurarConsola()$
        +preguntarUsarTrie() bool$
    }
    Diccionario <|-- DiccionarioLista
    Diccionario <|-- DiccionarioTrie
    DiccionarioTrie *-- "1..*" NodoTrie : raiz
    NodoTrie *-- "0..1" ListaPalabras : palabras
    NodoTrie --> NodoTrie : primerHijo / siguienteHermano
    DiccionarioTrie ..> ColaNodosTrie : usa en sugerir()
    Diccionario ..> ListaPalabras : sugerencias
    ServicioAutocompletado *-- "1" Diccionario
    Menu --> ServicioAutocompletado
    Menu ..> Benchmark
    Benchmark ..> DiccionarioLista
    Benchmark ..> DiccionarioTrie
```

## Cómo compilar y ejecutar

Hay que ejecutar el programa **desde la carpeta del proyecto** (donde está `datos/`), o desde una subcarpeta: el programa busca el diccionario subiendo de carpeta.

**VS Code con g++ (MinGW)**: abrir la carpeta del proyecto y, en la terminal:
```
g++ -std=c++14 -O2 main.cpp core/Texto.cpp core/ListaPalabras.cpp core/ColaNodosTrie.cpp core/DiccionarioLista.cpp core/DiccionarioTrie.cpp services/ServicioAutocompletado.cpp services/Benchmark.cpp ui/Menu.cpp -o autocompletado.exe
.\autocompletado.exe
```
Así funciona todo, pero **no se hace la verificación de fugas** (`_CrtDumpMemoryLeaks` solo existe en el compilador de Microsoft).

**VS Code con el compilador de Microsoft (para la prueba de fugas)**: abrir *"Developer PowerShell for VS 2022"*, ir a la carpeta del proyecto con `cd` y escribir `code .`. Luego, en la terminal de VS Code:
```
cl /EHsc /std:c++14 /utf-8 /MDd main.cpp core\*.cpp services\*.cpp ui\*.cpp /Fe:autocompletado.exe
.\autocompletado.exe
```
`/MDd` compila en modo Debug. Requiere Visual Studio o *Build Tools for Visual Studio* con "Desarrollo para el escritorio con C++".

**Visual Studio**: *Archivo → Abrir → Carpeta*. Detecta el `CMakeLists.txt`, que además copia el diccionario junto al ejecutable.

## Verificación de fugas de memoria

Con el compilador de Microsoft en modo Debug, al salir del programa (opción 0) se llama a `_CrtDumpMemoryLeaks()` y se muestra:

```
[Memoria] _CrtDumpMemoryLeaks: 0 fugas detectadas.
```

Cada estructura libera sus nodos en su destructor. El trie libera recursivamente hacia los hijos y con un ciclo hacia los hermanos. `main` destruye el servicio **antes** de revisar las fugas (por eso está dentro de un bloque `{ }`). Las clases que manejan memoria prohíben la copia (`= delete`) para evitar liberar dos veces la misma memoria.

## Tildes en la consola de Windows

`Menu::configurarConsola()` pone la salida en UTF-8 para mostrar tildes y ñ. La consola de Windows entrega lo que se escribe en Windows-1252, así que `asegurarUtf8()` lo convierte a UTF-8 antes de buscar. Igual se puede escribir sin tildes.

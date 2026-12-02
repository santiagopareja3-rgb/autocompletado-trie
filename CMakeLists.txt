cmake_minimum_required(VERSION 3.10)
project(Autocompletado CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(autocompletado
    main.cpp
    core/Texto.cpp
    core/ListaPalabras.cpp
    core/ColaNodosTrie.cpp
    core/DiccionarioLista.cpp
    core/DiccionarioTrie.cpp
    services/ServicioAutocompletado.cpp
    services/Benchmark.cpp
    ui/Menu.cpp
)

# Copia el diccionario junto al ejecutable
configure_file(datos/diccionario_es.txt ${CMAKE_CURRENT_BINARY_DIR}/datos/diccionario_es.txt COPYONLY)

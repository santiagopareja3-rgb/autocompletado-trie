// core/Texto.h
// Utilidades de texto. TODO el programa trabaja internamente en UTF-8.
//
// En UTF-8 las letras sin tilde ocupan 1 byte, pero á é í ó ú ü ñ ocupan 2 bytes
// (el primero siempre es 0xC3). Por ejemplo: 'ñ' = 0xC3 0xB1.
//
// La CLAVE de búsqueda de una palabra es la palabra en minúsculas y SIN TILDES
// (la ñ se conserva). Así el usuario puede escribir "cancion" y encontrar "canción".
#pragma once
#include <string>

// "Canción" -> "canción"  (minúsculas, conservando tildes)
std::string aMinusculas(const std::string& textoUtf8);

// "Canción" -> "cancion"  (minúsculas y sin tildes; la ñ se conserva)
std::string normalizarClave(const std::string& textoUtf8);

// true si 'texto' comienza con 'prefijo' (comparación byte a byte)
bool empiezaCon(const std::string& texto, const std::string& prefijo);

// Quita espacios, tabulaciones y saltos de línea al inicio y al final.
std::string recortar(const std::string& texto);

// true si la palabra (ya en minúsculas) solo tiene letras del español:
// a-z, á, é, í, ó, ú, ü, ñ
bool esPalabraValida(const std::string& palabraUtf8);

// La consola de Windows entrega el texto en Latin-1 (Windows-1252), no en UTF-8.
// Si el texto no es UTF-8 válido, se convierte de Latin-1 a UTF-8.
std::string asegurarUtf8(const std::string& texto);

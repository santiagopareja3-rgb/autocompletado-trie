// core/Texto.cpp
#include "Texto.h"

namespace {

const unsigned char PREFIJO_LATINO = 0xC3;   // primer byte de á é í ó ú ü ñ (y sus mayúsculas)

bool esMayusculaAscii(unsigned char c) { return c >= 'A' && c <= 'Z'; }
bool esMinusculaAscii(unsigned char c) { return c >= 'a' && c <= 'z'; }

// Segundo byte de una vocal con tilde o diéresis (ya en minúscula) -> vocal sin tilde.
// Devuelve 0 si no es una vocal con tilde.
char vocalSinTilde(unsigned char segundo) {
    switch (segundo) {
        case 0xA1: return 'a';   // á
        case 0xA9: return 'e';   // é
        case 0xAD: return 'i';   // í
        case 0xB3: return 'o';   // ó
        case 0xBA: return 'u';   // ú
        case 0xBC: return 'u';   // ü
    }
    return 0;
}

// En UTF-8 las mayúsculas latinas (À..Þ) van de 0xC3 0x80 a 0xC3 0x9E,
// y su minúscula está exactamente 0x20 más adelante (0xC3 0xA0 .. 0xC3 0xBE).
bool esSegundoByteMayuscula(unsigned char segundo) {
    return segundo >= 0x80 && segundo <= 0x9E && segundo != 0x97;   // 0x97 es '×', no es letra
}

}  // namespace

std::string aMinusculas(const std::string& texto) {
    std::string resultado = texto;
    for (size_t i = 0; i < resultado.size(); i++) {
        unsigned char c = static_cast<unsigned char>(resultado[i]);
        if (esMayusculaAscii(c)) {
            resultado[i] = static_cast<char>(c - 'A' + 'a');
        } else if (c == PREFIJO_LATINO && i + 1 < resultado.size()) {
            unsigned char segundo = static_cast<unsigned char>(resultado[i + 1]);
            if (esSegundoByteMayuscula(segundo)) {
                resultado[i + 1] = static_cast<char>(segundo + 0x20);
            }
            i++;   // ya se procesó el segundo byte
        }
    }
    return resultado;
}

std::string normalizarClave(const std::string& texto) {
    std::string minus = aMinusculas(texto);
    std::string clave;
    clave.reserve(minus.size());
    for (size_t i = 0; i < minus.size(); i++) {
        unsigned char c = static_cast<unsigned char>(minus[i]);
        if (c == PREFIJO_LATINO && i + 1 < minus.size()) {
            unsigned char segundo = static_cast<unsigned char>(minus[i + 1]);
            char vocal = vocalSinTilde(segundo);
            if (vocal != 0) {
                clave += vocal;          // á -> a (pasa de 2 bytes a 1)
            } else {
                clave += minus[i];       // ñ y otras letras: se dejan igual
                clave += minus[i + 1];
            }
            i++;
        } else {
            clave += minus[i];
        }
    }
    return clave;
}

bool empiezaCon(const std::string& texto, const std::string& prefijo) {
    if (prefijo.size() > texto.size()) return false;
    return texto.compare(0, prefijo.size(), prefijo) == 0;
}

std::string recortar(const std::string& texto) {
    const char* espacios = " \t\r\n";
    size_t inicio = texto.find_first_not_of(espacios);
    if (inicio == std::string::npos) return "";
    size_t fin = texto.find_last_not_of(espacios);
    return texto.substr(inicio, fin - inicio + 1);
}

bool esPalabraValida(const std::string& palabra) {
    if (palabra.empty()) return false;
    for (size_t i = 0; i < palabra.size(); i++) {
        unsigned char c = static_cast<unsigned char>(palabra[i]);
        if (esMinusculaAscii(c)) continue;
        if (c == PREFIJO_LATINO && i + 1 < palabra.size()) {
            unsigned char segundo = static_cast<unsigned char>(palabra[i + 1]);
            if (vocalSinTilde(segundo) != 0 || segundo == 0xB1) {   // vocal con tilde/diéresis o ñ
                i++;
                continue;
            }
        }
        return false;
    }
    return true;
}

std::string asegurarUtf8(const std::string& texto) {
    // 1) ¿Ya es UTF-8 válido? Se revisa que cada secuencia multibyte esté completa.
    bool esUtf8 = true;
    for (size_t i = 0; i < texto.size() && esUtf8;) {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        int continuaciones;
        if (c < 0x80) continuaciones = 0;
        else if ((c & 0xE0) == 0xC0) continuaciones = 1;
        else if ((c & 0xF0) == 0xE0) continuaciones = 2;
        else if ((c & 0xF8) == 0xF0) continuaciones = 3;
        else { esUtf8 = false; break; }

        for (int k = 1; k <= continuaciones; k++) {
            if (i + k >= texto.size() ||
                (static_cast<unsigned char>(texto[i + k]) & 0xC0) != 0x80) {
                esUtf8 = false;
                break;
            }
        }
        i += continuaciones + 1;
    }
    if (esUtf8) return texto;

    // 2) No es UTF-8: se interpreta como Latin-1 y cada byte >= 0x80 se vuelve 2 bytes.
    std::string resultado;
    resultado.reserve(texto.size() * 2);
    for (size_t i = 0; i < texto.size(); i++) {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        if (c < 0x80) {
            resultado += static_cast<char>(c);
        } else {
            resultado += static_cast<char>(0xC0 | (c >> 6));
            resultado += static_cast<char>(0x80 | (c & 0x3F));
        }
    }
    return resultado;
}

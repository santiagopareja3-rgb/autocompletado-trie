
#pragma once
#include <string>


std::string aMinusculas(const std::string& textoUtf8);


std::string normalizarClave(const std::string& textoUtf8);


bool empiezaCon(const std::string& texto, const std::string& prefijo);


std::string recortar(const std::string& texto);


bool esPalabraValida(const std::string& palabraUtf8);


std::string asegurarUtf8(const std::string& texto);

//
// Created by guero on 07/11/2025.
//

#ifndef LISTADINAMICA1_ALDEANO_H
#define LISTADINAMICA1_ALDEANO_H

#include <string>
#include <ostream>

class Aldeano {
    std::string nombre_;
    int  edad_{};
    char genero_{'?'};   // 'M'/'F'/otro
    int  salud_{100};    // 0..100

public:
    Aldeano() = default;
    Aldeano(std::string nombre, int edad, char genero, int salud)
            : nombre_(std::move(nombre)), edad_(edad), genero_(genero), salud_(salud) {}

    // Acceso (get/set)
    const std::string& getNombre() const { return nombre_; }
    void setNombre(const std::string& v) { nombre_ = v; }

    int  getEdad() const { return edad_; }
    void setEdad(int v) { edad_ = v; }

    char getGenero() const { return genero_; }
    void setGenero(char v) { genero_ = v; }

    int  getSalud() const { return salud_; }
    void setSalud(int v) { salud_ = v; }
};

inline std::ostream& operator<<(std::ostream& os, const Aldeano& a) {
    return os << a.getNombre() << " | " << a.getEdad()
              << " | " << a.getGenero() << " | " << a.getSalud();
}

#endif


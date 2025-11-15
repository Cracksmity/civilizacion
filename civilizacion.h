#ifndef CIVILIZACION_H_INCLUDED
#define CIVILIZACION_H_INCLUDED

#include <iostream>
#include <string>
#include <iomanip>
#include "ListaLigada.h"
#include "Aldeano.h"
using namespace std;

class Civilizacion {
private:
    string nombre;
    int x{};
    int y{};
    int puntuacion{};

    ListaLigada<Aldeano> aldeanos_;

public:
    Civilizacion() = default;
    Civilizacion(const string& nombre, int x, int y, int puntuacion) {
        Civilizacion::nombre = nombre;
        Civilizacion::x = x;
        Civilizacion::y = y;
        Civilizacion::puntuacion = puntuacion;
    }

    void setNombre(const string& valor) { nombre = valor; }
    [[nodiscard]] const string& getNombre() const { return nombre; }

    void setX(int valor) { x = valor; }
    [[nodiscard]] int getX() const { return x; }

    void setY(int valor) { y = valor; }
    [[nodiscard]] int getY() const { return y; }

    void setPuntuacion(int valor) { puntuacion = valor; }
    [[nodiscard]] int getPuntuacion() const { return puntuacion; }

    void agregarAldeanoInicio(const Aldeano& a) {
        aldeanos_.agregar_inicio(a);
        puntuacion+= 100;
    }
    void agregarAldeanoFinal(const Aldeano& a) {
        aldeanos_.agregar_final(a);
        puntuacion += 100;
    }

    bool eliminarAldeanoPrimero() {
        if (aldeanos_.size() == 0) return false;
        aldeanos_.eliminar_inicio();
        return true;
    }
    bool eliminarAldeanoUltimo() {
        if (aldeanos_.size() == 0) return false;
        aldeanos_.eliminar_final();
        return true;
    }

    [[nodiscard]] size_t totalAldeanos() const { return aldeanos_.size(); }

    [[nodiscard]] int indiceAldeanoPorNombre(const std::string& nombre) const {
        for (size_t i = 0; i < aldeanos_.size(); ++i) {
            if (aldeanos_[i].getNombre() == nombre) return static_cast<int>(i);
        }
        return -1;
    }

    Aldeano* buscarAldeano(const std::string& nombre) {
        int idx = indiceAldeanoPorNombre(nombre);
        if (idx < 0) return nullptr;
        return &aldeanos_[static_cast<size_t>(idx)];
    }

    template <typename Ostream>
    void mostrarAldeanosTabla(Ostream& os) const {
        os << std::left
           << std::setw(20) << "Nombre"
           << std::setw(6)  << "Edad"
           << std::setw(8)  << "Genero"
           << std::setw(7)  << "Salud" << '\n';
        os << std::string(20+6+8+7, '-') << '\n';
        for (size_t i = 0; i < aldeanos_.size(); ++i) {
            const auto& a = aldeanos_[i];
            os << std::left
               << std::setw(20) << a.getNombre()
               << std::setw(6)  << a.getEdad()
               << std::setw(8)  << a.getGenero()
               << std::setw(7)  << a.getSalud() << '\n';
        }
    }

    friend std::ostream& operator<<(std::ostream& os, const Civilizacion& c) {
        return os << "Civilizacion{nombre=" << c.nombre
                  << ", x=" << c.x << ", y=" << c.y
                  << ", puntaje=" << c.puntuacion
                  << ", #aldeanos=" << c.aldeanos_.size() << "}";
    }

};


#endif //
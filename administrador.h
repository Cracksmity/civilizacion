//
// Created by guero on 31/10/2025.
//

#ifndef LISTADINAMICA1_ADMINISTRADOR_H
#define LISTADINAMICA1_ADMINISTRADOR_H

#include <string>
#include <utility>
#include "civilizacion.h"
#include "lista_dinamica.h"

class Administrador {
private:
    std::string usuario;
    ListaDinamica<Civilizacion> civilizaciones;

public:
    Administrador() = default;
    explicit Administrador(std::string  usuario)
        : usuario(std::move(usuario)) {}

    void setUsuario(const std::string& u) { usuario = u; }
    [[nodiscard]] const std::string& getUsuario() const { return usuario; }

    inline void agregar_final(const Civilizacion& c)       { civilizaciones.agregar_final(c); }
    inline void agregar_inicio(const Civilizacion& c)      { civilizaciones.agregar_inicio(c); }
    inline void agregar(const Civilizacion& c, size_t pos) { civilizaciones.agregar(c, pos); }

    inline void eliminar_final()      { civilizaciones.eliminar_final(); }
    inline void eliminar_inicio()     { civilizaciones.eliminar_inicio(); }
    inline void eliminar(size_t pos)  { civilizaciones.eliminar(pos); }

    [[nodiscard]] inline size_t total() const { return civilizaciones.getContador(); }  // <<-- faltaba

    [[nodiscard]] inline const ListaDinamica<Civilizacion>& getCivilizaciones() const { return civilizaciones; }
    inline ListaDinamica<Civilizacion>& getCivilizaciones() { return civilizaciones; }
};

#endif //LISTADINAMICA1_ADMINISTRADOR_H

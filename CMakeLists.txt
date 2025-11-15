cmake_minimum_required(VERSION 3.30.5)
project(ListaDinamica1)

set(CMAKE_CXX_STANDARD 20)

add_executable(ListaDinamica1 main.cpp
        civilizacion.h
        Aldeano.h
        lista_dinamica.h
        administrador.h
        menu.h
        ListaLigada.h)

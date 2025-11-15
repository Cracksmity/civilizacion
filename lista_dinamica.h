#ifndef LISTA_DINAMICA_H_INCLUDED
#define LISTA_DINAMICA_H_INCLUDED

#include <iostream>
using namespace std;

template<typename T>
class ListaDinamica {
private:
    T* arreglo;
    size_t contador;
    size_t capacidad;

    // Asegura capacidad suficiente (duplica hasta alcanzar la requerida)
    void reservar_mas(size_t requerida) {
        if (requerida <= capacidad) return;
        size_t nueva_cap = capacidad == 0 ? 1 : capacidad;
        while (nueva_cap < requerida) nueva_cap *= 2;

        T* nuevo = new T[nueva_cap];
        for (size_t i = 0; i < contador; ++i) {
            nuevo[i] = arreglo[i];
        }
        delete[] arreglo;
        arreglo = nuevo;
        capacidad = nueva_cap;
    }

public:
    ListaDinamica() : arreglo(nullptr), contador(0), capacidad(0) {}

    ~ListaDinamica() { delete[] arreglo; }

    ListaDinamica(const ListaDinamica& o)
        : arreglo(nullptr), contador(o.contador), capacidad(o.capacidad) {
        if (capacidad) {
            arreglo = new T[capacidad];
            for (size_t i = 0; i < contador; ++i) arreglo[i] = o.arreglo[i];
        }
    }

    ListaDinamica& operator=(const ListaDinamica& o) {
        if (this == &o) return *this;
        T* nuevo = nullptr;
        if (o.capacidad) {
            nuevo = new T[o.capacidad];
            for (size_t i = 0; i < o.contador; ++i) nuevo[i] = o.arreglo[i];
        }
        delete[] arreglo;
        arreglo = nuevo;
        capacidad = o.capacidad;
        contador  = o.contador;
        return *this;
    }

    // Operaciones
    void agregar_final(const T& valor) {
        reservar_mas(contador + 1);
        arreglo[contador++] = valor;
    }

    void agregar_inicio(const T& valor) {
        reservar_mas(contador + 1);
        for (size_t i = contador; i > 0; --i) {
            arreglo[i] = arreglo[i - 1];
        }
        arreglo[0] = valor;
        ++contador;
    }

    void agregar(const T& valor, size_t pos) {
        if (pos > contador) {
            cout << "Posicion invalida\n";
            return;
        }
        reservar_mas(contador + 1);
        for (size_t i = contador; i > pos; --i) {
            arreglo[i] = arreglo[i - 1];
        }
        arreglo[pos] = valor;
        ++contador;
    }

    void eliminar_final() {
        if (contador == 0) return;
        --contador;
    }

    void eliminar_inicio() {
        if (contador == 0) return;
        for (size_t i = 0; i + 1 < contador; ++i) {
            arreglo[i] = arreglo[i + 1];
        }
        --contador;
    }

    void eliminar(size_t pos) {
        if (contador == 0) return;
        if (pos >= contador) {
            cout << "Posicion invalida\n";
            return;
        }
        for (size_t i = pos; i + 1 < contador; ++i) {
            arreglo[i] = arreglo[i + 1];
        }
        --contador;
    }

    void mostrar() const {
        cout << "[";
        for (size_t i = 0; i < contador; ++i) {
            cout << arreglo[i];
            if (i + 1 < contador) cout << ",";
        }
        cout << "]\n";
    }

    bool vacia() const { return contador == 0; }

    size_t getContador() const { return contador; }

    T& operator[](size_t pos) { return arreglo[pos]; }
    const T& operator[](size_t pos) const { return arreglo[pos]; }
};

#endif // LISTA_DINAMICA_H_INCLUDED


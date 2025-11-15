//
// Created by guero on 25/10/2025.
//

#ifndef LISTALIGADA_LISTALIGADA_H
#define LISTALIGADA_LISTALIGADA_H

#include <iostream>
#include <stdexcept>
using namespace std;

template<typename T>
class ListaLigada {
    struct Node {
        T dato;
        Node* sig;

        explicit Node(const T& dato) : dato(dato), sig(nullptr) {}
    };

    Node* inicio;
    size_t contador;

public:
    ListaLigada() : inicio(nullptr), contador(0) {}
    ~ListaLigada() {
        cout << "Liberando nodos... ";
        while (!vacia()) {
            eliminar_inicio();
        }

        cout << "Lista vacia" << endl;
    }

    void agregar_inicio(const T& dato) {
        Node* nuevo = new Node(dato);
        nuevo->sig = inicio;
        inicio = nuevo;
        ++contador;
    }

    void agregar_final(const T& dato) {
        if(vacia()) {
            agregar_inicio(dato);
            return;
        }
        Node* temp = inicio;
        // Buscar el nodo que apunte a null en su siguiente
        while (temp->sig != nullptr){
            temp = temp->sig;
        }
        Node* nuevo = new Node(dato);
        temp->sig = nuevo;
        contador++;
    }

    void eliminar_inicio() {
        if (vacia()){
            cout << "Lista vacia, no se puede eliminar" << endl;
            return;
        }
        Node* temp = inicio;
        inicio = inicio->sig;
        delete temp;
        contador--;

    }

    void eliminar_final(){
        if(vacia()){
            cout <<"Lista vacia no se puede eliminar" << endl;
            return;
        }
        if (contador == 1){ // inicio -> sig == null
            eliminar_inicio();
            return;
        }
        Node* temp = inicio;
        // buscar el penultimo nodo
        while (temp->sig->sig != nullptr){
            temp = temp-> sig;
        }
        // guardar el ultimo nodo
        Node* nodo_eliminar = temp -> sig;
        // liberar el ultimo nodo
        delete nodo_eliminar;
        // apuntar a nulo el penultimo->sig
        temp-> sig = nullptr;
        contador--;
    }

    void penultimo() {
        if (vacia() || inicio->sig == nullptr) {
            cout << "Lista vacia o con un solo elemento no hay penultimo" << endl;
            return;
        }
        Node* slow = inicio;
        Node* fast = inicio->sig;
        while (fast->sig != nullptr) {
            slow = slow->sig;
            fast = fast->sig;
        }
        cout << slow->dato << endl;
    }


    [[nodiscard]] size_t size() const { return contador; }
    bool vacia() const { return inicio == nullptr; }


    void print() const {
        Node* temp = inicio;
        while (temp != nullptr) {
            cout << temp->dato << endl;
            temp = temp->sig;
        }
    }

    T& operator[](size_t posicion) {
        if (posicion >= contador) throw std::out_of_range("Posicion fuera de rango");
        Node* temp = inicio;
        size_t cont = 0;
        while (cont < posicion) { temp = temp->sig; ++cont; }
        return temp->dato;
    }
    const T& operator[](size_t posicion) const {
        if (posicion >= contador) throw std::out_of_range("Posicion fuera de rango");
        Node* temp = inicio;
        size_t cont = 0;
        while (cont < posicion) { temp = temp->sig; ++cont; }
        return temp->dato;
    }
};

#endif // LISTALIGADA_LISTALIGADA_H


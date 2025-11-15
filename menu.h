//
// Created by guero on 31/10/2025.
//

#ifndef LISTADINAMICA1_MENU_H
#define LISTADINAMICA1_MENU_H

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

#include "administrador.h"
#include "civilizacion.h"
#include "Aldeano.h"

using namespace std;


inline int leerEntero(const string& prompt) {
    while (true) {
        cout << prompt;
        int v;
        if (cin >> v) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return v;
        }
        cout << "Entrada invalida. Intenta de nuevo.\n";
        cin.clear();
        cin.ignore(::numeric_limits<::streamsize>::max(), '\n');
    }
}

inline string leerLinea(const ::string& prompt) {
    cout << prompt;
    string s;
    getline(::cin, s);
    return s;
}

inline Civilizacion leerCivilizacion() {
    Civilizacion c;
    c.setNombre(leerLinea("Nombre: "));
    c.setX((int)leerEntero("Ubicacion x (entero): "));
    c.setY((int)leerEntero("Ubicacion y (entero): "));
    c.setPuntuacion((int)leerEntero("Puntuacion (entero): "));
    return c;
}

inline Aldeano capturarAldeano() {
    string nombre; int edad; char genero; int salud;
    nombre = leerLinea("Nombre: ");
    edad   = leerEntero("Edad: ");
    cout << "Genero (M/F): ";
    cin >> genero;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    salud  = leerEntero("Salud (0..100): ");
    return Aldeano(nombre, edad, genero, salud);
}

// ===================== Reporte (tabla) =====================
inline void imprimirResumen(const Administrador& adm) {
    const int WN = 22, WX = 8, WY = 8, WP = 12;

    cout << "\n"
         << left
         << setw(WN) << "Nombre"
         << setw(WX) << "x"
         << setw(WY) << "y"
         << setw(WP) << "Puntuacion" << "\n";

    cout << setw(WN) << string(WN-1,'-')
         << setw(WX) << string(WX-1,'-')
         << setw(WY) << string(WY-1,'-')
         << setw(WP) << string(WP-1,'-') << "\n";

    const auto& lista = adm.getCivilizaciones();
    size_t n = adm.total();

    for (size_t i = 0; i < n; ++i) {
        const Civilizacion& c = lista[i];
        cout << left
             << setw(WN) << c.getNombre()
             << setw(WX) << c.getX()
             << setw(WY) << c.getY()
             << setw(WP) << c.getPuntuacion()
             << "\n";
    }
    if (n == 0) cout << "(sin civilizaciones)\n";
    cout << "\n";
}

// ===================== Submenú por civilización =====================
inline void submenuCivilizacion(Civilizacion& c) {
    while (true) {
        cout << "\n== Submenu de '" << c.getNombre() << "' ==\n"
             << "1) Agregar aldeano al INICIO (+100)\n"
             << "2) Agregar aldeano al FINAL  (+100)\n"
             << "3) Eliminar PRIMER aldeano\n"
             << "4) Eliminar ULTIMO aldeano\n"
             << "5) Buscar aldeano (por nombre)\n"
             << "6) Modificar aldeano (por nombre)\n"
             << "7) Mostrar aldeanos (tabla)\n"
             << "0) Volver\n"
             << "Opcion: ";
        int op;
        if (!(cin >> op)) { cin.clear(); cin.ignore(1<<20, '\n'); continue; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (op == 0) break;

        switch (op) {
            case 1: {
                cout << "\n-- Alta INICIO --\n";
                Aldeano a = capturarAldeano();
                c.agregarAldeanoInicio(a); // +100
                cout << "Aldeano agregado. Puntaje: " << c.getPuntuacion() << "\n";
            } break;
            case 2: {
                cout << "\n-- Alta FINAL --\n";
                Aldeano a = capturarAldeano();
                c.agregarAldeanoFinal(a); // +100
                cout << "Aldeano agregado. Puntaje: " << c.getPuntuacion() << "\n";
            } break;
            case 3: {
                cout << (c.eliminarAldeanoPrimero() ? "Eliminado.\n" : "Lista vacia.\n");
            } break;
            case 4: {
                cout << (c.eliminarAldeanoUltimo() ? "Eliminado.\n" : "Lista vacia.\n");
            } break;
            case 5: {
                string nombre = leerLinea("Nombre a buscar: ");
                Aldeano* p = c.buscarAldeano(nombre);
                if (p) cout << "Encontrado: " << *p << "\n";
                else   cout << "No encontrado.\n";
            } break;
            case 6: {
                string nombre = leerLinea("Nombre a modificar: ");
                Aldeano* p = c.buscarAldeano(nombre);
                if (!p) { cout << "No encontrado.\n"; break; }
                cout << "Actual: " << *p << "\n";
                while (true) {
                    cout << "  1) nombre  2) edad  3) genero  4) salud  0) salir\n  Opcion: ";
                    int m; if (!(cin >> m)) { cin.clear(); cin.ignore(1<<20, '\n'); continue; }
                    cin.ignore(1<<20, '\n');
                    if (m == 0) break;
                    switch (m) {
                        case 1: { string v = leerLinea("Nuevo nombre: "); p->setNombre(v);} break;
                        case 2: { int v = leerEntero("Nueva edad: ");       p->setEdad(v);} break;
                        case 3: { char v; cout << "Genero: "; cin >> v; cin.ignore(1<<20,'\n'); p->setGenero(v);} break;
                        case 4: { int v = leerEntero("Salud: ");             p->setSalud(v);} break;
                        default: break;
                    }
                    cout << "Modificado: " << *p << "\n";
                }
            } break;
            case 7: {
                cout << "\n";
                c.mostrarAldeanosTabla(cout);
            } break;
            default: break;
        }
    }
}

// ===================== Menú principal (Administrador) =====================
inline void run_menu(Administrador& admin) {
    while (true) {
        cout << "\n===== MENU =====\n"
             << "1) Agregar al final\n"
             << "2) Agregar al inicio\n"
             << "3) Insertar en posicion\n"
             << "4) Eliminar al final\n"
             << "5) Eliminar al inicio\n"
             << "6) Eliminar en posicion\n"
             << "7) Total\n"
             << "8) Resumen (tabla)\n"
             << "9) Buscar civilizacion por nombre\n"
             << "0) Salir\n";

        int op = (int)leerEntero("Opcion: ");
        cout << "\n";

        switch (op) {
            case 1:
                cout << "== Agregar al final ==\n";
                admin.agregar_final(leerCivilizacion());
                cout << "Agregada.\n"; break;
            case 2:
                cout << "== Agregar al inicio ==\n";
                admin.agregar_inicio(leerCivilizacion());
                cout << "Agregada.\n"; break;
            case 3: {
                cout << "== Insertar en posicion ==\n";
                Civilizacion c = leerCivilizacion();
                size_t pos = (size_t)leerEntero("Posicion (0..total): ");
                admin.agregar(c, pos);
                cout << "Insertada en " << pos << ".\n"; break;
            }
            case 4:
                if (admin.total() == 0) ::cout << "No hay elementos.\n";
                else { admin.eliminar_final(); ::cout << "Eliminada.\n"; }
                break;
            case 5:
                if (admin.total() == 0) ::cout << "No hay elementos.\n";
                else { admin.eliminar_inicio(); ::cout << "Eliminada.\n"; }
                break;
            case 6:
                if (admin.total() == 0) ::cout << "No hay elementos.\n";
                else {
                    size_t pos = (size_t)leerEntero("Posicion (0..total-1): ");
                    admin.eliminar(pos);
                    cout << "Eliminada posicion " << pos << ".\n";
                }
                break;
            case 7:
                cout << "Total: " << admin.total() << "\n"; break;
            case 8:
                cout << "== Resumen ==\n"; imprimirResumen(admin); break;

            case 9: { // Buscar y administrar aldeanos
                if (admin.total() == 0) { cout << "No hay civilizaciones.\n"; break; }
                string nombre = leerLinea("Nombre de la civilizacion: ");

                auto& lista = admin.getCivilizaciones();       // <-- NO const
                int idx = -1;
                for (size_t i = 0; i < admin.total(); ++i) {
                    if (lista[i].getNombre() == nombre) { idx = (int)i; break; }
                }

                if (idx < 0) {
                    cout << "No encontrada.\n";
                } else {
                    Civilizacion& ref = lista[(size_t)idx];    // referencia modificable directa
                    submenuCivilizacion(ref);
                }

            } break;

            case 0:
                cout << "Saliendo...\n"; return;

            default:
                cout << "Opcion no valida.\n"; break;
        }
    }
}

inline void run_menu() {
    Administrador admin(leerLinea("Usuario administrador: "));
    run_menu(admin);
}

#endif // LISTADINAMICA1_MENU_H


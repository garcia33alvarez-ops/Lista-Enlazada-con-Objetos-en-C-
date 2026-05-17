#include <iostream>
#include <string>
using namespace std;

class Alumno {
public:
    string nombres;
    string apellidos;
    string carnet;
    string email;
    string telefono;
    float  notas[5];

    float promedio() {
        float suma = 0;
        for (int i = 0; i < 5; i++) {
            suma += notas[i];
        }
        return suma / 5;
    }
};

class Nodo {
public:
    Alumno dato;
    Nodo*  siguiente;

    Nodo(Alumno a) {
        dato      = a;
        siguiente = nullptr;
    }
};

class ListaEnlazada {
private:
    Nodo* cabeza;

public:
    ListaEnlazada() {
        cabeza = nullptr;
    }

    void insertar(Alumno a) {
        Nodo* nuevo = new Nodo(a);

        if (cabeza == nullptr) {
            cabeza = nuevo;
        } else {
            Nodo* actual = cabeza;
            while (actual->siguiente != nullptr) {
                actual = actual->siguiente;
            }
            actual->siguiente = nuevo;
        }
    }

    void mostrar() {
        if (cabeza == nullptr) {
            cout << "La lista esta vacia." << endl;
            return;
        }

        Nodo* actual = cabeza;
        int   contador = 1;

        while (actual != nullptr) {
            cout << "\n===== Alumno " << contador << " =====" << endl;
            cout << "Nombres   : " << actual->dato.nombres   << endl;
            cout << "Apellidos : " << actual->dato.apellidos << endl;
            cout << "Carnet    : " << actual->dato.carnet    << endl;
            cout << "Email     : " << actual->dato.email     << endl;
            cout << "Telefono  : " << actual->dato.telefono  << endl;
            cout << "Notas     : ";
            for (int i = 0; i < 5; i++) {
                cout << actual->dato.notas[i];
                if (i < 4) cout << ", ";
            }
            cout << endl;
            cout << "Promedio  : " << actual->dato.promedio() << endl;

            actual = actual->siguiente;
            contador++;
        }
    }

    void liberar() {
        Nodo* actual = cabeza;
        while (actual != nullptr) {
            Nodo* temp = actual;
            actual = actual->siguiente;
            delete temp;
        }
        cabeza = nullptr;
    }
};

float pedirNota(int numero) {
    float nota;
    do {
        cout << "  Nota " << numero << " (0-10): ";
        cin  >> nota;
        cin.ignore();
        if (nota < 0 || nota > 10) {
            cout << "  Valor invalido. Debe estar entre 0 y 10." << endl;
        }
    } while (nota < 0 || nota > 10);
    return nota;
}

int main() {

    ListaEnlazada lista;
    string respuesta;

    do {
        Alumno a;

        cout << "\n--- Ingresar datos del alumno ---" << endl;

        cout << "Nombres   : ";
        getline(cin, a.nombres);

        cout << "Apellidos : ";
        getline(cin, a.apellidos);

        cout << "Carnet    : ";
        getline(cin, a.carnet);

        cout << "Email     : ";
        getline(cin, a.email);

        cout << "Telefono  : ";
        getline(cin, a.telefono);

        cout << "Ingrese las 5 notas:" << endl;
        for (int i = 0; i < 5; i++) {
            a.notas[i] = pedirNota(i + 1);
        }

        lista.insertar(a);

        cout << "\n¿Desea agregar otro alumno? (s/n): ";
        getline(cin, respuesta);

    } while (respuesta == "s" || respuesta == "S");

    cout << "\n\n========== LISTA DE ALUMNOS ==========" << endl;
    lista.mostrar();

    lista.liberar();

    return 0;
}
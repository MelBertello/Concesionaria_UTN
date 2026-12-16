#include <iostream>
#include <cstring>
#include "Vehiculo.h"
#include "Fecha.h"
using namespace std;

Vehiculo::Vehiculo() {
    idVehiculo = 0;
    strcpy(patente, "");
    strcpy(marca, "");
    strcpy(modelo, "");
    anio = 0;
    strcpy(tipo, "");
    estadoVehiculo = 1;
    kilometros = 0;
    precioVenta = 0;
    disponible = true;
    estado = true;
}

void Vehiculo::setIdVehiculo(int id) { idVehiculo = id; }
void Vehiculo::setPatente(const char* pat) { strcpy(patente, pat); }
void Vehiculo::setMarca(const char* mar) { strcpy(marca, mar); }
void Vehiculo::setModelo(const char* mod) { strcpy(modelo, mod); }
void Vehiculo::setAnio(int a) { anio = a; }
void Vehiculo::setTipo(const char* t) { strcpy(tipo, t); }
void Vehiculo::setEstadoVehiculo(int estVeh) { estadoVehiculo = estVeh; }
void Vehiculo::setKilometros(int km) { kilometros = km; }
void Vehiculo::setPrecioVenta(float precio) { precioVenta = precio; }
void Vehiculo::setDisponible(bool disp) { disponible = disp; }
void Vehiculo::setEstado(bool est) { estado = est; }

int Vehiculo::getIdVehiculo() { return idVehiculo; }
const char* Vehiculo::getPatente() { return patente; }
const char* Vehiculo::getMarca() { return marca; }
const char* Vehiculo::getModelo() { return modelo; }
int Vehiculo::getAnio() { return anio; }
const char* Vehiculo::getTipo() { return tipo; }
int Vehiculo::getEstadoVehiculo() { return estadoVehiculo; }
int Vehiculo::getKilometros() { return kilometros; }
float Vehiculo::getPrecioVenta() { return precioVenta; }
bool Vehiculo::getDisponible() { return disponible; }
bool Vehiculo::getEstado() { return estado; }


void Vehiculo::cargar(const char* pat) {
    char aux[30];
    int anioActual = Fecha::obtenerFechaActual().getAnio();

    if (strlen(pat) > 0) {
        setPatente(pat);
    } else {
        cout << "Patente: ";
        cin >> aux;
        setPatente(aux);
    }

    cout << "Marca: ";
    cin >> aux;
    setMarca(aux);

    cout << "Modelo: ";
    cin >> aux;
    setModelo(aux);

    cout << "Anio de fabricacion (1900 - " << anioActual << "): ";
    cin >> anio;
    while (cin.fail() || anio < 1900 || anio > anioActual) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Anio invalido. Ingrese un anio entre 1900 y " << anioActual << ": ";
        cin >> anio;
    }

    int opcionTipo;
    cout << "Tipo de vehiculo:" << endl;
    cout << "  1. Auto" << endl;
    cout << "  2. Camioneta" << endl;
    cout << "  3. SUV" << endl;
    cout << "  4. Utilitario" << endl;
    cout << "  5. Moto" << endl;
    cout << "  6. Coupe" << endl;
    cout << "Opcion: ";
    cin >> opcionTipo;
    while (cin.fail() || opcionTipo < 1 || opcionTipo > 6) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Opcion invalida. Ingrese un numero del 1 al 6: ";
        cin >> opcionTipo;
    }

    switch (opcionTipo) {
        case 1: setTipo("Auto"); break;
        case 2: setTipo("Camioneta"); break;
        case 3: setTipo("SUV"); break;
        case 4: setTipo("Utilitario"); break;
        case 5: setTipo("Moto"); break;
        case 6: setTipo("Coupe"); break;
    }

    cout << "Estado (1: Nuevo, 2: Usado): ";
    cin >> estadoVehiculo;
    while (cin.fail() || (estadoVehiculo != 1 && estadoVehiculo != 2)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Opcion invalida. Ingrese 1 (Nuevo) o 2 (Usado): ";
        cin >> estadoVehiculo;
    }

    if (estadoVehiculo == 2) {
        cout << "Kilometros: ";
        cin >> kilometros;
        while (cin.fail() || kilometros <= 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Kilometraje invalido. Un vehiculo usado debe tener mas de 0 km: ";
            cin >> kilometros;
        }
    } else {
        kilometros = 0;
    }

    cout << "Precio de venta: ";
    cin >> precioVenta;
    while (cin.fail() || precioVenta <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Precio invalido. Ingrese un monto mayor a 0: ";
        cin >> precioVenta;
    }

    disponible = true;
    estado = true;
}

void Vehiculo::mostrar() {
    cout << "ID: " << idVehiculo << endl;
    cout << "Patente: " << patente << endl;
    cout << "Vehiculo: " << marca << " " << modelo << " (" << anio << ")" << endl;
    cout << "Tipo: " << tipo << endl;
    if (estadoVehiculo == 1) {
        cout << "Estado: Nuevo (0 km)" << endl;
    } else {
        cout << "Estado: Usado (" << kilometros << " km)" << endl;
    }
    cout << "Precio de venta: $" << precioVenta << endl;
    if (disponible == true) {
        cout << "Disponible: Si" << endl;
    } else {
        cout << "Disponible: No" << endl;
    }
}

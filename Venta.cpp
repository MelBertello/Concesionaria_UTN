#include <iostream>
#include "Venta.h"
using namespace std;

Venta::Venta() {
    idVenta = 0;
    idVehiculo = 0;
    idCliente = 0;
    idVendedor = 0;
    precioFinal = 0;
    estado = true;
}

void Venta::setIdVenta(int id) {
    idVenta = id;
}

void Venta::setIdVehiculo(int idVeh) {
    idVehiculo = idVeh;
}

void Venta::setIdCliente(int idCli) {
    idCliente = idCli;
}

void Venta::setIdVendedor(int idVen) {
    idVendedor = idVen;
}

void Venta::setFechaVenta(Fecha f) {
    fechaVenta = f;
}

void Venta::setPrecioFinal(float precio) {
    if (precio > 0) {
        precioFinal = precio;
    }
}

void Venta::setEstado(bool est) {
    estado = est;
}

int Venta::getIdVenta() {
    return idVenta;
}

int Venta::getIdVehiculo() {
    return idVehiculo;
}

int Venta::getIdCliente() {
    return idCliente;
}

int Venta::getIdVendedor() {
    return idVendedor;
}

Fecha Venta::getFechaVenta() {
    return fechaVenta;
}

float Venta::getPrecioFinal() {
    return precioFinal;
}

bool Venta::getEstado() {
    return estado;
}

// Pide solo fecha y precio final. Los IDs de vehiculo, cliente y vendedor
// los asigna el menu (registrarVenta) despues de validar que existan.
void Venta::cargar() {
    int d, m, a;

    cout << "Fecha de la venta (dia mes anio): ";
    cin >> d >> m >> a;
    while (cin.fail() || !Fecha::EsValida(d, m, a)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Fecha invalida o futura. Ingrese nuevamente (dia mes anio): ";
        cin >> d >> m >> a;
    }
    fechaVenta = Fecha(d, m, a);

    cout << "Precio final acordado: ";
    cin >> precioFinal;
    while (cin.fail() || precioFinal <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Precio invalido. Ingrese un monto mayor a 0: ";
        cin >> precioFinal;
    }

    estado = true;
}

void Venta::mostrar() {
    cout << "ID Venta: " << idVenta << endl;
    cout << "ID Vehiculo: " << idVehiculo << endl;
    cout << "ID Cliente: " << idCliente << endl;
    cout << "Legajo vendedor: " << idVendedor << endl;
    cout << "Fecha: ";
    fechaVenta.mostrar();
    cout << endl;
    cout << "Precio final: $" << precioFinal << endl;
}

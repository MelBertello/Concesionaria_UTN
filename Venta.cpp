#include <iostream>
#include "Venta.h"
#include "Utiles.h"
using namespace std;

Venta::Venta() {
  idVenta = 0;
  idVehiculo = 0;
  idCliente = 0;
  idVendedor = 0;
  precioFinal = 0;
  estado = true;
}

void Venta::setIdVenta(int id) { idVenta = id; }
void Venta::setIdVehiculo(int idVeh) { idVehiculo = idVeh; }
void Venta::setIdCliente(int idCli) { idCliente = idCli; }
void Venta::setIdVendedor(int idVen) { idVendedor = idVen; }
void Venta::setFechaVenta(Fecha f) { fechaVenta = f; }
void Venta::setPrecioFinal(float precio) { precioFinal = precio; }
void Venta::setEstado(bool est) { estado = est; }

int Venta::getIdVenta() { return idVenta; }
int Venta::getIdVehiculo() { return idVehiculo; }
int Venta::getIdCliente() { return idCliente; }
int Venta::getIdVendedor() { return idVendedor; }
Fecha Venta::getFechaVenta() { return fechaVenta; }
float Venta::getPrecioFinal() { return precioFinal; }
bool Venta::getEstado() { return estado; }

// Pide solo fecha y precio final. Los IDs de vehiculo, cliente y vendedor
// se asignan desde el menu, una vez validado que existan.
void Venta::cargar() {
  cout << "Fecha de la venta" << endl;
  fechaVenta = leerFecha();

  cout << "Precio final acordado: ";
  precioFinal = leerFloat();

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

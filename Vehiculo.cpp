#include <iostream>
#include <cstring>
#include "Vehiculo.h"
#include "Utiles.h"
using namespace std;

Vehiculo::Vehiculo() {
  idVehiculo = 0;
  patente[0] = '\0';
  marca[0] = '\0';
  modelo[0] = '\0';
  anio = 0;
  tipo[0] = '\0';
  estadoVehiculo = 1;
  precioVenta = 0;
  disponible = true;
  estado = true;
}

void Vehiculo::setIdVehiculo(int id) { idVehiculo = id; }

void Vehiculo::setPatente(const char* pat) {
  strncpy(patente, pat, 9);
  patente[9] = '\0';
}

void Vehiculo::setMarca(const char* mar) {
  strncpy(marca, mar, 29);
  marca[29] = '\0';
}

void Vehiculo::setModelo(const char* mod) {
  strncpy(modelo, mod, 29);
  modelo[29] = '\0';
}

void Vehiculo::setAnio(int a) { anio = a; }

void Vehiculo::setTipo(const char* t) {
  strncpy(tipo, t, 19);
  tipo[19] = '\0';
}

void Vehiculo::setEstadoVehiculo(int estVeh) { estadoVehiculo = estVeh; }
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
float Vehiculo::getPrecioVenta() { return precioVenta; }
bool Vehiculo::getDisponible() { return disponible; }
bool Vehiculo::getEstado() { return estado; }

// El ID se asigna desde el menu (no se pide aca)
void Vehiculo::cargar() {
  char aux[30];

  cout << "Patente: ";
  leerTexto(aux, 10);
  setPatente(aux);

  cout << "Marca: ";
  leerTexto(aux, 30);
  setMarca(aux);

  cout << "Modelo: ";
  leerTexto(aux, 30);
  setModelo(aux);

  cout << "Anio de fabricacion: ";
  anio = leerEntero();

  cout << "Tipo (auto, camioneta, etc.): ";
  leerTexto(aux, 20);
  setTipo(aux);

  cout << "Estado (1: Nuevo, 2: Usado): ";
  estadoVehiculo = leerEntero();
  while (estadoVehiculo != 1 && estadoVehiculo != 2) {
    cout << "Ingrese 1 o 2: ";
    estadoVehiculo = leerEntero();
  }

  cout << "Precio de venta: ";
  precioVenta = leerFloat();

  disponible = true;
  estado = true;
}

void Vehiculo::mostrar() {
  cout << "ID: " << idVehiculo << endl;
  cout << "Patente: " << patente << endl;
  cout << "Vehiculo: " << marca << " " << modelo << " (" << anio << ")" << endl;
  cout << "Tipo: " << tipo << endl;
  cout << "Estado: " << (estadoVehiculo == 1 ? "Nuevo" : "Usado") << endl;
  cout << "Precio de venta: $" << precioVenta << endl;
  cout << "Disponible: " << (disponible ? "Si" : "No") << endl;
}

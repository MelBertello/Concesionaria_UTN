#include <iostream>
#include <cstring>
#include "Vehiculo.h"
using namespace std;

Vehiculo::Vehiculo() {
  idVehiculo = 0;
  strcpy(patente, "");
  strcpy(marca, "");
  strcpy(modelo, "");
  anio = 0;
  strcpy(tipo, "");
  estadoVehiculo = 1;
  precioVenta = 0;
  disponible = true;
  estado = true;
}

void Vehiculo::setIdVehiculo(int id) {
  idVehiculo = id;
}

void Vehiculo::setPatente(const char* pat) {
  strcpy(patente, pat);
}

void Vehiculo::setMarca(const char* mar) {
  strcpy(marca, mar);
}

void Vehiculo::setModelo(const char* mod) {
  strcpy(modelo, mod);
}

void Vehiculo::setAnio(int a) {
  anio = a;
}

void Vehiculo::setTipo(const char* t) {
  strcpy(tipo, t);
}

void Vehiculo::setEstadoVehiculo(int estVeh) {
  estadoVehiculo = estVeh;
}

void Vehiculo::setPrecioVenta(float precio) {
  precioVenta = precio;
}

void Vehiculo::setDisponible(bool disp) {
  disponible = disp;
}

void Vehiculo::setEstado(bool est) {
  estado = est;
}

int Vehiculo::getIdVehiculo() {
  return idVehiculo;
}

const char* Vehiculo::getPatente() {
  return patente;
}

const char* Vehiculo::getMarca() {
  return marca;
}

const char* Vehiculo::getModelo() {
  return modelo;
}

int Vehiculo::getAnio() {
  return anio;
}

const char* Vehiculo::getTipo() {
  return tipo;
}

int Vehiculo::getEstadoVehiculo() {
  return estadoVehiculo;
}

float Vehiculo::getPrecioVenta() {
  return precioVenta;
}

bool Vehiculo::getDisponible() {
  return disponible;
}

bool Vehiculo::getEstado() {
  return estado;
}

// El ID no se pide aca: lo asigna el menu antes de guardar
void Vehiculo::cargar() {
  char aux[30];

  cout << "Patente: ";
  cin >> aux;
  setPatente(aux);

  cout << "Marca: ";
  cin >> aux;
  setMarca(aux);

  cout << "Modelo: ";
  cin >> aux;
  setModelo(aux);

  cout << "Anio de fabricacion: ";
  cin >> anio;

  cout << "Tipo (auto, camioneta, etc.): ";
  cin >> aux;
  setTipo(aux);

  cout << "Estado (1: Nuevo, 2: Usado): ";
  cin >> estadoVehiculo;
  while (estadoVehiculo != 1 && estadoVehiculo != 2) {
    cout << "Ingrese 1 o 2: ";
    cin >> estadoVehiculo;
  }

  cout << "Precio de venta: ";
  cin >> precioVenta;

  disponible = true;
  estado = true;
}

void Vehiculo::mostrar() {
  cout << "ID: " << idVehiculo << endl;
  cout << "Patente: " << patente << endl;
  cout << "Vehiculo: " << marca << " " << modelo << " (" << anio << ")" << endl;
  cout << "Tipo: " << tipo << endl;
  if (estadoVehiculo == 1) {
    cout << "Estado: Nuevo" << endl;
  } else {
    cout << "Estado: Usado" << endl;
  }
  cout << "Precio de venta: $" << precioVenta << endl;
  if (disponible == true) {
    cout << "Disponible: Si" << endl;
  } else {
    cout << "Disponible: No" << endl;
  }
}

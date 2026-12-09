#include <iostream>
#include <cstring>
#include "Cliente.h"
using namespace std;

Cliente::Cliente() {
  strcpy(dniCuit, "");
  strcpy(direccion, "");
  strcpy(telefono, "");
  strcpy(email, "");
}

void Cliente::setDniCuit(const char* dni) {
  strcpy(dniCuit, dni);
}

void Cliente::setDireccion(const char* dir) {
  strcpy(direccion, dir);
}

void Cliente::setTelefono(const char* tel) {
  strcpy(telefono, tel);
}

void Cliente::setEmail(const char* mail) {
  strcpy(email, mail);
}

const char* Cliente::getDniCuit() {
  return dniCuit;
}

const char* Cliente::getDireccion() {
  return direccion;
}

const char* Cliente::getTelefono() {
  return telefono;
}

const char* Cliente::getEmail() {
  return email;
}

// El ID no se pide aca: lo asigna el menu antes de guardar
void Cliente::cargar() {
  char aux[60];

  cout << "DNI o CUIT: ";
  cin >> aux;
  setDniCuit(aux);

  cout << "Apellido: ";
  cin >> aux;
  setApellido(aux);

  cout << "Nombre: ";
  cin >> aux;
  setNombre(aux);

  cout << "Direccion: ";
  cin.ignore();
  cin.getline(aux, 60);
  setDireccion(aux);

  cout << "Telefono: ";
  cin >> aux;
  setTelefono(aux);

  cout << "Email: ";
  cin >> aux;
  setEmail(aux);

  estado = true;
}

void Cliente::mostrar() {
  cout << "ID: " << id << endl;
  cout << "DNI/CUIT: " << dniCuit << endl;
  cout << "Apellido y nombre: " << apellido << ", " << nombre << endl;
  cout << "Direccion: " << direccion << endl;
  cout << "Telefono: " << telefono << endl;
  cout << "Email: " << email << endl;
}

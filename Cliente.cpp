#include <iostream>
#include <cstring>
#include "Cliente.h"
#include "Utiles.h"
using namespace std;

Cliente::Cliente() {
  dniCuit[0] = '\0';
  direccion[0] = '\0';
  telefono[0] = '\0';
  email[0] = '\0';
}

void Cliente::setDniCuit(const char* dni) {
  strncpy(dniCuit, dni, 14);
  dniCuit[14] = '\0';
}

void Cliente::setDireccion(const char* dir) {
  strncpy(direccion, dir, 59);
  direccion[59] = '\0';
}

void Cliente::setTelefono(const char* tel) {
  strncpy(telefono, tel, 19);
  telefono[19] = '\0';
}

void Cliente::setEmail(const char* mail) {
  strncpy(email, mail, 49);
  email[49] = '\0';
}

const char* Cliente::getDniCuit() { return dniCuit; }
const char* Cliente::getDireccion() { return direccion; }
const char* Cliente::getTelefono() { return telefono; }
const char* Cliente::getEmail() { return email; }

// El ID se asigna desde el menu (no se pide aca)
void Cliente::cargar() {
  char aux[60];

  cout << "DNI o CUIT: ";
  leerTexto(aux, 15);
  setDniCuit(aux);

  cout << "Apellido: ";
  leerTexto(aux, 40);
  setApellido(aux);

  cout << "Nombre: ";
  leerTexto(aux, 40);
  setNombre(aux);

  cout << "Direccion: ";
  leerTexto(aux, 60);
  setDireccion(aux);

  cout << "Telefono: ";
  leerTexto(aux, 20);
  setTelefono(aux);

  cout << "Email: ";
  leerTexto(aux, 50);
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

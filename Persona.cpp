#include <cstring>
#include "Persona.h"

Persona::Persona() {
  id = 0;
  apellido[0] = '\0';
  nombre[0] = '\0';
  estado = true;
}

void Persona::setId(int i) { id = i; }

void Persona::setApellido(const char* ape) {
  strncpy(apellido, ape, 39);
  apellido[39] = '\0';
}

void Persona::setNombre(const char* nom) {
  strncpy(nombre, nom, 39);
  nombre[39] = '\0';
}

void Persona::setEstado(bool e) { estado = e; }

int Persona::getId() { return id; }
const char* Persona::getApellido() { return apellido; }
const char* Persona::getNombre() { return nombre; }
bool Persona::getEstado() { return estado; }

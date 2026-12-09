#include <cstring>
#include "Persona.h"

Persona::Persona() {
  id = 0;
  strcpy(apellido, "");
  strcpy(nombre, "");
  estado = true;
}

void Persona::setId(int i) {
  id = i;
}

void Persona::setApellido(const char* ape) {
  strcpy(apellido, ape);
}

void Persona::setNombre(const char* nom) {
  strcpy(nombre, nom);
}

void Persona::setEstado(bool e) {
  estado = e;
}

int Persona::getId() {
  return id;
}

const char* Persona::getApellido() {
  return apellido;
}

const char* Persona::getNombre() {
  return nombre;
}

bool Persona::getEstado() {
  return estado;
}

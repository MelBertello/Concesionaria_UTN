#pragma once
#include "Persona.h"

class Cliente : public Persona {
private:
  char dniCuit[15];
  char direccion[60];
  char telefono[20];
  char email[50];
public:
  Cliente();

  void setDniCuit(const char* dni);
  void setDireccion(const char* dir);
  void setTelefono(const char* tel);
  void setEmail(const char* mail);

  const char* getDniCuit();
  const char* getDireccion();
  const char* getTelefono();
  const char* getEmail();

  void cargar();
  void mostrar();
};

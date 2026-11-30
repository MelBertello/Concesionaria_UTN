#pragma once

class Persona {
protected:
  int id;
  char apellido[40];
  char nombre[40];
  bool estado;
public:
  Persona();
  void setId(int i);
  void setApellido(const char* ape);
  void setNombre(const char* nom);
  void setEstado(bool e);

  int getId();
  const char* getApellido();
  const char* getNombre();
  bool getEstado();
};

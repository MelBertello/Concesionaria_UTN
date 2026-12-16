#pragma once

class Fecha {
private:
  int dia;
  int mes;
  int anio;
public:
    Fecha();
  Fecha(int d, int m, int a);

  void setDia(int d);
  void setMes(int m);
  void setAnio(int a);

  int getDia();
  int getMes();
  int getAnio();

  void mostrar();
  static Fecha obtenerFechaActual();
  static bool EsValida(int d,int m,int a);
};

#pragma once

class Fecha {
private:
  int dia;
  int mes;
  int anio;
public:
  Fecha(int d = 1, int m = 1, int a = 2026);

  void setDia(int d);
  void setMes(int m);
  void setAnio(int a);

  int getDia();
  int getMes();
  int getAnio();

  void mostrar();

  static bool esValida(int d, int m, int a);
};

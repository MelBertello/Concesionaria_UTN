#include <iostream>
#include <iomanip>
#include "Fecha.h"
using namespace std;

bool Fecha::esValida(int d, int m, int a) {
  if (a <= 0 || m < 1 || m > 12 || d < 1) {
    return false;
  }
  int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if ((a % 4 == 0 && a % 100 != 0) || a % 400 == 0) {
    dias[1] = 29;
  }
  return d <= dias[m - 1];
}

Fecha::Fecha(int d, int m, int a) {
  if (esValida(d, m, a)) {
    dia = d;
    mes = m;
    anio = a;
  } else {
    dia = 1;
    mes = 1;
    anio = 2026;
  }
}

void Fecha::setDia(int d) {
  if (d >= 1 && d <= 31) dia = d;
}

void Fecha::setMes(int m) {
  if (m >= 1 && m <= 12) mes = m;
}

void Fecha::setAnio(int a) {
  if (a > 0) anio = a;
}

int Fecha::getDia() { return dia; }
int Fecha::getMes() { return mes; }
int Fecha::getAnio() { return anio; }

void Fecha::mostrar() {
  cout << setfill('0') << setw(2) << dia << "/" << setw(2) << mes << "/" << anio << setfill(' ');
}

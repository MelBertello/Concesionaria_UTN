#include <iostream>
#include "Fecha.h"
using namespace std;

Fecha::Fecha(int d, int m, int a) {
  dia = 1;
  mes = 1;
  anio = 2026;
  setDia(d);
  setMes(m);
  setAnio(a);
}

// Si el valor no es valido, se deja el que ya tenia
void Fecha::setDia(int d) {
  if (d >= 1 && d <= 31) {
    dia = d;
  }
}

void Fecha::setMes(int m) {
  if (m >= 1 && m <= 12) {
    mes = m;
  }
}

void Fecha::setAnio(int a) {
  if (a > 0) {
    anio = a;
  }
}

int Fecha::getDia() {
  return dia;
}

int Fecha::getMes() {
  return mes;
}

int Fecha::getAnio() {
  return anio;
}

void Fecha::mostrar() {
  cout << dia << "/" << mes << "/" << anio;
}
bool Fecha::EsValida(int d, int m, int a) {
    if (a < 1900 || a > 2100) return false;
    if (m < 1 || m > 12) return false;
    int diasMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((a % 4 == 0 && a % 100 != 0) || (a % 400 == 0)) {
        diasMes[1] = 29;
    }
    return d >= 1 && d <= diasMes[m - 1];
}

#include <iostream>
#include "Utiles.h"
using namespace std;

void leerTexto(char *destino, int tam) {
  cin >> ws;
  cin.getline(destino, tam);
  if (cin.fail()) {
    cin.clear();
    cin.ignore(10000, '\n');
  }
}

int leerEntero() {
  int n;
  cin >> n;
  while (cin.fail()) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Valor invalido, ingrese un numero: ";
    cin >> n;
  }
  cin.ignore(10000, '\n');
  return n;
}

float leerFloat() {
  float n;
  cin >> n;
  while (cin.fail()) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Valor invalido, ingrese un numero: ";
    cin >> n;
  }
  cin.ignore(10000, '\n');
  return n;
}

Fecha leerFecha() {
  int d, m, a;
  cout << "Dia: ";
  d = leerEntero();
  cout << "Mes: ";
  m = leerEntero();
  cout << "Anio: ";
  a = leerEntero();
  while (!Fecha::esValida(d, m, a)) {
    cout << "Fecha invalida, vuelva a ingresarla." << endl;
    cout << "Dia: ";
    d = leerEntero();
    cout << "Mes: ";
    m = leerEntero();
    cout << "Anio: ";
    a = leerEntero();
  }
  return Fecha(d, m, a);
}

void pausar() {
  cout << endl << "Presione Enter para continuar...";
  cin.get();
}

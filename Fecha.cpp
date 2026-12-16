#include <iostream>
#include <ctime>
#include "Fecha.h"
using namespace std;

Fecha::Fecha() {
    time_t t = time(nullptr);
    tm* ahora = localtime(&t);

    dia = ahora->tm_mday;
    mes = ahora->tm_mon + 1;       // tm_mon va de 0 a 11
    anio = ahora->tm_year + 1900;  // tm_year cuenta desde 1900
}

Fecha::Fecha(int d, int m, int a) {
    *this = obtenerFechaActual();
    if (EsValida(d, m, a)) {
        dia = d;
        mes = m;
        anio = a;
    }
}

Fecha Fecha::obtenerFechaActual() {
    Fecha hoy;
    return hoy;
}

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
    if (a >= 1900 && a <= obtenerFechaActual().getAnio()) {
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
    Fecha hoy = obtenerFechaActual();

    if (a < 1900 || a > hoy.getAnio()) return false;
    if (m < 1 || m > 12) return false;

    int diasMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((a % 4 == 0 && a % 100 != 0) || (a % 400 == 0)) {
        diasMes[1] = 29;
    }
    if (d < 1 || d > diasMes[m - 1]) return false;

    // Bloquea fechas futuras comparando en formato AAAAMMDD
    int fechaIngresada = a * 10000 + m * 100 + d;
    int fechaHoy = hoy.getAnio() * 10000 + hoy.getMes() * 100 + hoy.getDia();
    if (fechaIngresada > fechaHoy) return false;

    return true;
}

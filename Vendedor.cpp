#include <iostream>
#include "Vendedor.h"
#include "ArchivoVenta.h"
using namespace std;

Vendedor::Vendedor() {
    porcentajeComision = 0;
}

void Vendedor::setFechaIngreso(Fecha f) {
    fechaIngreso = f;
}

void Vendedor::setPorcentajeComision(float porc) {
    if (porc >= 0 && porc < 100) {
        porcentajeComision = porc;
    }
}

Fecha Vendedor::getFechaIngreso() {
    return fechaIngreso;
}

float Vendedor::getPorcentajeComision() {
    return porcentajeComision;
}

// Suma las comisiones de las ventas de este vendedor en el mes y anio indicados
float Vendedor::calcularComisionMensual(int mes, int anio) {
    ArchivoVenta archivo;
    float acu = 0;
    int cant = archivo.contarRegistros();

    for (int i = 0; i < cant; i++) {
        Venta reg = archivo.leer(i);
        if (reg.getEstado() == true && reg.getIdVendedor() == id
            && reg.getFechaVenta().getMes() == mes
            && reg.getFechaVenta().getAnio() == anio) {
            acu += reg.getPrecioFinal() * porcentajeComision / 100;
        }
    }
    return acu;
}


void Vendedor::cargar() {
    char aux[40];
    int d, m, a;

    cout << "Apellido: ";
    cin >> aux;
    setApellido(aux);

    cout << "Nombre: ";
    cin >> aux;
    setNombre(aux);

    cout << "Fecha de ingreso (dia mes anio): ";
    cin >> d >> m >> a;
    while (cin.fail() || !Fecha::EsValida(d, m, a)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Fecha invalida o futura. Ingrese nuevamente (dia mes anio): ";
        cin >> d >> m >> a;
    }
    fechaIngreso = Fecha(d, m, a);

    cout << "Porcentaje de comision (0 a menor que 100, ejemplo 3.5): ";
    cin >> porcentajeComision;
    while (cin.fail() || porcentajeComision < 0 || porcentajeComision >= 100) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Comision invalida. Ingrese un valor mayor o igual a 0 y menor a 100: ";
        cin >> porcentajeComision;
    }

    estado = true;
}

void Vendedor::mostrar() {
    cout << "Legajo: " << id << endl;
    cout << "Apellido y nombre: " << apellido << ", " << nombre << endl;
    cout << "Fecha de ingreso: ";
    fechaIngreso.mostrar();
    cout << endl;
    cout << "Comision: " << porcentajeComision << "%" << endl;
}

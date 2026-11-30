#include <iostream>
#include "Vendedor.h"
#include "ArchivoVenta.h"
#include "Utiles.h"
using namespace std;

Vendedor::Vendedor() {
  porcentajeComision = 0;
}

void Vendedor::setFechaIngreso(Fecha f) { fechaIngreso = f; }
void Vendedor::setPorcentajeComision(float porc) { porcentajeComision = porc; }

Fecha Vendedor::getFechaIngreso() { return fechaIngreso; }
float Vendedor::getPorcentajeComision() { return porcentajeComision; }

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

// El ID se asigna desde el menu (no se pide aca)
void Vendedor::cargar() {
  char aux[40];

  cout << "Apellido: ";
  leerTexto(aux, 40);
  setApellido(aux);

  cout << "Nombre: ";
  leerTexto(aux, 40);
  setNombre(aux);

  cout << "Fecha de ingreso" << endl;
  fechaIngreso = leerFecha();

  cout << "Porcentaje de comision (0 a 100): ";
  porcentajeComision = leerFloat();
  while (porcentajeComision < 0 || porcentajeComision > 100) {
    cout << "Debe estar entre 0 y 100: ";
    porcentajeComision = leerFloat();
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

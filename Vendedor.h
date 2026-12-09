#pragma once
#include "Persona.h"
#include "Fecha.h"

class Vendedor : public Persona {
private:
  Fecha fechaIngreso;
  float porcentajeComision;
public:
  Vendedor();

  void setFechaIngreso(Fecha f);
  void setPorcentajeComision(float porc);

  Fecha getFechaIngreso();
  float getPorcentajeComision();

  // Metodo agregado para el reporte mensual solicitado
  float calcularComisionMensual(int mes, int anio);

  void cargar();
  void mostrar();
};

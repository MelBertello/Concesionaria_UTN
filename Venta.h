#pragma once
#include "Fecha.h"

class Venta {
private:
  int idVenta;
  int idVehiculo;
  int idCliente;
  int idVendedor;
  Fecha fechaVenta;
  float precioFinal;
  bool estado;
public:
  Venta();

  void setIdVenta(int id);
  void setIdVehiculo(int idVeh);
  void setIdCliente(int idCli);
  void setIdVendedor(int idVen);
  void setFechaVenta(Fecha f);
  void setPrecioFinal(float precio);
  void setEstado(bool est);

  int getIdVenta();
  int getIdVehiculo();
  int getIdCliente();
  int getIdVendedor();
  Fecha getFechaVenta();
  float getPrecioFinal();
  bool getEstado();

  void cargar();
  void mostrar();
};

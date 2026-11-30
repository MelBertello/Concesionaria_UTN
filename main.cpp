#include <iostream>
#include <iomanip>
#include <cstring>
#include <new>
#include "ArchivoVehiculo.h"
#include "ArchivoCliente.h"
#include "ArchivoVendedor.h"
#include "ArchivoVenta.h"
#include "Utiles.h"
using namespace std;

/* ===================== VEHICULOS ===================== */

void altaVehiculo() {
  ArchivoVehiculo archivo;
  Vehiculo reg;

  reg.cargar();
  if (archivo.buscarPorPatente(reg.getPatente()) != -1) {
    cout << "Ya existe un vehiculo con esa patente." << endl;
    return;
  }

  reg.setIdVehiculo(archivo.contarRegistros() + 1);
  if (archivo.guardar(reg)) {
    cout << "Vehiculo guardado con ID " << reg.getIdVehiculo() << endl;
  } else {
    cout << "No se pudo guardar el vehiculo." << endl;
  }
}

void listarVehiculos(bool soloDisponibles) {
  ArchivoVehiculo archivo;
  int cant = archivo.contarRegistros();
  int mostrados = 0;

  for (int i = 0; i < cant; i++) {
    Vehiculo reg = archivo.leer(i);
    if (reg.getEstado() == true && (!soloDisponibles || reg.getDisponible() == true)) {
      reg.mostrar();
      cout << endl;
      mostrados++;
    }
  }
  if (mostrados == 0) {
    cout << "No hay vehiculos para mostrar." << endl;
  }
}

void consultarVehiculo() {
  ArchivoVehiculo archivo;
  char patente[10];

  cout << "Patente: ";
  leerTexto(patente, 10);

  int pos = archivo.buscarPorPatente(patente);
  if (pos == -1) {
    cout << "No existe un vehiculo con esa patente." << endl;
  } else {
    Vehiculo reg = archivo.leer(pos);
    reg.mostrar();
  }
}

void bajaVehiculo() {
  ArchivoVehiculo archivo;

  cout << "ID del vehiculo a dar de baja: ";
  int id = leerEntero();

  int pos = archivo.buscarPorId(id);
  if (pos == -1) {
    cout << "No existe el vehiculo." << endl;
    return;
  }

  Vehiculo reg = archivo.leer(pos);
  reg.setEstado(false);
  if (archivo.guardar(reg, pos)) {
    cout << "Vehiculo dado de baja." << endl;
  } else {
    cout << "No se pudo dar de baja." << endl;
  }
}

void menuVehiculos() {
  int op = -1;
  while (op != 0) {
    cout << endl << "--- VEHICULOS ---" << endl;
    cout << "1. Alta de vehiculo" << endl;
    cout << "2. Listar vehiculos" << endl;
    cout << "3. Listar vehiculos disponibles" << endl;
    cout << "4. Consultar por patente" << endl;
    cout << "5. Baja de vehiculo" << endl;
    cout << "0. Volver" << endl;
    cout << "Opcion: ";
    op = leerEntero();
    cout << endl;

    if (op == 1) altaVehiculo();
    else if (op == 2) listarVehiculos(false);
    else if (op == 3) listarVehiculos(true);
    else if (op == 4) consultarVehiculo();
    else if (op == 5) bajaVehiculo();
    if (op != 0) pausar();
  }
}

/* ===================== CLIENTES ===================== */

void altaCliente() {
  ArchivoCliente archivo;
  Cliente reg;

  reg.cargar();
  if (archivo.buscarPorDni(reg.getDniCuit()) != -1) {
    cout << "Ya existe un cliente con ese DNI/CUIT." << endl;
    return;
  }

  reg.setId(archivo.contarRegistros() + 1);
  if (archivo.guardar(reg)) {
    cout << "Cliente guardado con ID " << reg.getId() << endl;
  } else {
    cout << "No se pudo guardar el cliente." << endl;
  }
}

// Listado ordenado alfabeticamente por apellido (vector dinamico + burbujeo)
void listarClientesOrdenados() {
  ArchivoCliente archivo;
  int total = archivo.contarRegistros();
  int cant = 0;

  for (int i = 0; i < total; i++) {
    Cliente reg = archivo.leer(i);
    if (reg.getEstado() == true) cant++;
  }
  if (cant == 0) {
    cout << "No hay clientes para mostrar." << endl;
    return;
  }

  Cliente *vec = new (nothrow) Cliente[cant];
  if (vec == nullptr) {
    cout << "No se pudo asignar memoria." << endl;
    return;
  }

  int j = 0;
  for (int i = 0; i < total; i++) {
    Cliente reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      vec[j] = reg;
      j++;
    }
  }

  for (int i = 0; i < cant - 1; i++) {
    for (j = 0; j < cant - 1 - i; j++) {
      if (strcmp(vec[j].getApellido(), vec[j + 1].getApellido()) > 0) {
        Cliente aux = vec[j];
        vec[j] = vec[j + 1];
        vec[j + 1] = aux;
      }
    }
  }

  for (int i = 0; i < cant; i++) {
    vec[i].mostrar();
    cout << endl;
  }

  delete[] vec;
}

void consultarCliente() {
  ArchivoCliente archivo;
  char dni[15];

  cout << "DNI o CUIT: ";
  leerTexto(dni, 15);

  int pos = archivo.buscarPorDni(dni);
  if (pos == -1) {
    cout << "No existe un cliente con ese DNI/CUIT." << endl;
  } else {
    Cliente reg = archivo.leer(pos);
    reg.mostrar();
  }
}

void bajaCliente() {
  ArchivoCliente archivo;

  cout << "ID del cliente a dar de baja: ";
  int id = leerEntero();

  int pos = archivo.buscarPorId(id);
  if (pos == -1) {
    cout << "No existe el cliente." << endl;
    return;
  }

  Cliente reg = archivo.leer(pos);
  reg.setEstado(false);
  if (archivo.guardar(reg, pos)) {
    cout << "Cliente dado de baja." << endl;
  } else {
    cout << "No se pudo dar de baja." << endl;
  }
}

void menuClientes() {
  int op = -1;
  while (op != 0) {
    cout << endl << "--- CLIENTES ---" << endl;
    cout << "1. Alta de cliente" << endl;
    cout << "2. Listar clientes (por apellido)" << endl;
    cout << "3. Consultar por DNI/CUIT" << endl;
    cout << "4. Baja de cliente" << endl;
    cout << "0. Volver" << endl;
    cout << "Opcion: ";
    op = leerEntero();
    cout << endl;

    if (op == 1) altaCliente();
    else if (op == 2) listarClientesOrdenados();
    else if (op == 3) consultarCliente();
    else if (op == 4) bajaCliente();
    if (op != 0) pausar();
  }
}

/* ===================== VENDEDORES ===================== */

void altaVendedor() {
  ArchivoVendedor archivo;
  Vendedor reg;

  reg.cargar();
  reg.setId(archivo.contarRegistros() + 1);
  if (archivo.guardar(reg)) {
    cout << "Vendedor guardado con legajo " << reg.getId() << endl;
  } else {
    cout << "No se pudo guardar el vendedor." << endl;
  }
}

void listarVendedores() {
  ArchivoVendedor archivo;
  int cant = archivo.contarRegistros();
  int mostrados = 0;

  for (int i = 0; i < cant; i++) {
    Vendedor reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      reg.mostrar();
      cout << endl;
      mostrados++;
    }
  }
  if (mostrados == 0) {
    cout << "No hay vendedores para mostrar." << endl;
  }
}

void bajaVendedor() {
  ArchivoVendedor archivo;

  cout << "Legajo del vendedor a dar de baja: ";
  int id = leerEntero();

  int pos = archivo.buscarPorId(id);
  if (pos == -1) {
    cout << "No existe el vendedor." << endl;
    return;
  }

  Vendedor reg = archivo.leer(pos);
  reg.setEstado(false);
  if (archivo.guardar(reg, pos)) {
    cout << "Vendedor dado de baja." << endl;
  } else {
    cout << "No se pudo dar de baja." << endl;
  }
}

void menuVendedores() {
  int op = -1;
  while (op != 0) {
    cout << endl << "--- VENDEDORES ---" << endl;
    cout << "1. Alta de vendedor" << endl;
    cout << "2. Listar vendedores" << endl;
    cout << "3. Baja de vendedor" << endl;
    cout << "0. Volver" << endl;
    cout << "Opcion: ";
    op = leerEntero();
    cout << endl;

    if (op == 1) altaVendedor();
    else if (op == 2) listarVendedores();
    else if (op == 3) bajaVendedor();
    if (op != 0) pausar();
  }
}

/* ===================== VENTAS ===================== */

void registrarVenta() {
  ArchivoVehiculo archVeh;
  ArchivoCliente archCli;
  ArchivoVendedor archVen;
  ArchivoVenta archVenta;
  char texto[15];

  // Vehiculo (por patente, tiene que estar disponible)
  cout << "Patente del vehiculo: ";
  leerTexto(texto, 10);
  int posVeh = archVeh.buscarPorPatente(texto);
  if (posVeh == -1) {
    cout << "No existe el vehiculo." << endl;
    return;
  }
  Vehiculo veh = archVeh.leer(posVeh);
  if (veh.getDisponible() == false) {
    cout << "El vehiculo no esta disponible." << endl;
    return;
  }

  // Cliente (por DNI/CUIT)
  cout << "DNI o CUIT del cliente: ";
  leerTexto(texto, 15);
  int posCli = archCli.buscarPorDni(texto);
  if (posCli == -1) {
    cout << "No existe el cliente. Primero hay que darlo de alta." << endl;
    return;
  }
  Cliente cli = archCli.leer(posCli);

  // Vendedor (por legajo)
  cout << "Legajo del vendedor: ";
  int legajo = leerEntero();
  int posVen = archVen.buscarPorId(legajo);
  if (posVen == -1) {
    cout << "No existe el vendedor." << endl;
    return;
  }

  Venta venta;
  venta.cargar();
  venta.setIdVenta(archVenta.contarRegistros() + 1);
  venta.setIdVehiculo(veh.getIdVehiculo());
  venta.setIdCliente(cli.getId());
  venta.setIdVendedor(legajo);

  if (archVenta.guardar(venta)) {
    veh.setDisponible(false);
    archVeh.guardar(veh, posVeh);
    cout << "Venta registrada con ID " << venta.getIdVenta() << endl;
  } else {
    cout << "No se pudo registrar la venta." << endl;
  }
}

void listarVentas() {
  ArchivoVenta archivo;
  int cant = archivo.contarRegistros();
  int mostradas = 0;

  for (int i = 0; i < cant; i++) {
    Venta reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      reg.mostrar();
      cout << endl;
      mostradas++;
    }
  }
  if (mostradas == 0) {
    cout << "No hay ventas para mostrar." << endl;
  }
}

void menuVentas() {
  int op = -1;
  while (op != 0) {
    cout << endl << "--- VENTAS ---" << endl;
    cout << "1. Registrar venta" << endl;
    cout << "2. Listar ventas" << endl;
    cout << "0. Volver" << endl;
    cout << "Opcion: ";
    op = leerEntero();
    cout << endl;

    if (op == 1) registrarVenta();
    else if (op == 2) listarVentas();
    if (op != 0) pausar();
  }
}

/* ===================== INFORMES ===================== */

void reporteComisiones() {
  ArchivoVendedor archivo;

  cout << "Mes: ";
  int mes = leerEntero();
  cout << "Anio: ";
  int anio = leerEntero();

  float total = 0;
  int cant = archivo.contarRegistros();

  cout << endl << "COMISIONES A PAGAR - " << mes << "/" << anio << endl;
  for (int i = 0; i < cant; i++) {
    Vendedor reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      float comision = reg.calcularComisionMensual(mes, anio);
      cout << reg.getApellido() << ", " << reg.getNombre() << " | $" << comision << endl;
      total += comision;
    }
  }
  cout << "Total de comisiones: $" << total << endl;
}

void menuInformes() {
  int op = -1;
  while (op != 0) {
    cout << endl << "--- INFORMES ---" << endl;
    cout << "1. Comisiones mensuales a pagar" << endl;
    cout << "2. Recaudacion mensual/anual (pendiente)" << endl;
    cout << "3. Ventas por vendedor (pendiente)" << endl;
    cout << "4. Tipos de vehiculos mas vendidos (pendiente)" << endl;
    cout << "0. Volver" << endl;
    cout << "Opcion: ";
    op = leerEntero();
    cout << endl;

    if (op == 1) reporteComisiones();
    else if (op >= 2 && op <= 4) cout << "Todavia no esta desarrollado." << endl;
    if (op != 0) pausar();
  }
}

/* ===================== CONFIGURACION ===================== */

void menuConfiguracion() {
  int op = -1;
  while (op != 0) {
    cout << endl << "--- CONFIGURACION ---" << endl;
    cout << "1. Copia de seguridad (pendiente)" << endl;
    cout << "2. Restaurar copia de seguridad (pendiente)" << endl;
    cout << "3. Exportar a CSV (pendiente)" << endl;
    cout << "0. Volver" << endl;
    cout << "Opcion: ";
    op = leerEntero();
    cout << endl;

    if (op >= 1 && op <= 3) cout << "Todavia no esta desarrollado." << endl;
    if (op != 0) pausar();
  }
}

/* ===================== MENU PRINCIPAL ===================== */

int main() {
  cout << fixed << setprecision(2);

  int op = -1;
  while (op != 0) {
    cout << endl << "=== CONCESIONARIA ===" << endl;
    cout << "1. Vehiculos" << endl;
    cout << "2. Clientes" << endl;
    cout << "3. Vendedores" << endl;
    cout << "4. Ventas" << endl;
    cout << "5. Informes" << endl;
    cout << "6. Configuracion" << endl;
    cout << "0. Salir" << endl;
    cout << "Opcion: ";
    op = leerEntero();

    if (op == 1) menuVehiculos();
    else if (op == 2) menuClientes();
    else if (op == 3) menuVendedores();
    else if (op == 4) menuVentas();
    else if (op == 5) menuInformes();
    else if (op == 6) menuConfiguracion();
  }
  return 0;
}

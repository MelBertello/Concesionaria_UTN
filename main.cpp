#include <iostream>
#include <cstring>
#include <cstdio>
#include "ArchivoVehiculo.h"
#include "ArchivoCliente.h"
#include "ArchivoVendedor.h"
#include "ArchivoVenta.h"
using namespace std;

// Lee un numero entero. Si el usuario escribe letras, vuelve a pedirlo
int leerEntero() {
  int n;
  cin >> n;
  while (cin.fail()) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Valor invalido. Ingrese un numero: ";
    cin >> n;
  }
  return n;
}

// Pide confirmacion (S/N). Devuelve true si la respuesta es S
bool confirmar(const char* mensaje) {
  char resp;
  cout << mensaje << " (S/N): ";
  cin >> resp;
  while (resp != 'S' && resp != 's' && resp != 'N' && resp != 'n') {
    cout << "Opcion invalida. Ingrese S o N: ";
    cin >> resp;
  }
  return resp == 'S' || resp == 's';
}

// Convierte una fecha en un numero AAAAMMDD para poder compararlas
int fechaNum(Fecha f) {
  return f.getAnio() * 10000 + f.getMes() * 100 + f.getDia();
}

void pausar() {
  cout << endl << "Presione Enter para continuar...";
  cin.ignore();
  cin.get();
}

/* ===================== VEHICULOS ===================== */

void altaVehiculo() {
  ArchivoVehiculo archivo;
  Vehiculo reg;
  char patente[10];

  cout << "Patente: ";
  cin >> patente;

  if (archivo.buscarPorPatente(patente) != -1) {
    cout << "Ya existe un vehiculo con esa patente." << endl;
    return;
  }

  reg.cargar(patente);
  reg.setIdVehiculo(archivo.contarRegistros() + 1);

  cout << endl;
  reg.mostrar();
  cout << endl;

  if (confirmar("Confirma el alta de este vehiculo?") == false) {
    cout << "Alta cancelada." << endl;
    return;
  }

  if (archivo.guardar(reg)) {
    cout << "Vehiculo guardado con ID " << reg.getIdVehiculo() << endl;
  } else {
    cout << "No se pudo guardar el vehiculo." << endl;
  }
}

void bajaVehiculo() {
  ArchivoVehiculo archivo;
  int id;

  cout << "ID del vehiculo a dar de baja: ";
  id = leerEntero();

  int pos = archivo.buscarPorId(id);
  if (pos == -1) {
    cout << "No existe el vehiculo." << endl;
    return;
  }

  Vehiculo reg = archivo.leer(pos);
  if (reg.getEstado() == false) {
    cout << "El vehiculo ya esta dado de baja." << endl;
    return;
  }

  cout << endl;
  reg.mostrar();
  cout << endl;

  if (confirmar("Confirma la baja de este vehiculo?")) {
    reg.setEstado(false);
    if (archivo.guardar(reg, pos)) {
      cout << "Vehiculo dado de baja." << endl;
    } else {
      cout << "No se pudo dar de baja." << endl;
    }
  } else {
    cout << "Baja cancelada." << endl;
  }
}

void modificarVehiculo() {
  ArchivoVehiculo archivo;
  int id;

  cout << "ID del vehiculo a modificar: ";
  id = leerEntero();

  int pos = archivo.buscarPorId(id);
  if (pos == -1) {
    cout << "No existe el vehiculo." << endl;
    return;
  }

  Vehiculo reg = archivo.leer(pos);
  if (reg.getEstado() == false) {
    cout << "El vehiculo esta dado de baja." << endl;
    return;
  }

  float nuevoPrecio;
  cout << "Precio actual: $" << reg.getPrecioVenta() << endl;
  cout << "Nuevo precio de venta: ";
  cin >> nuevoPrecio;
  while (cin.fail() || nuevoPrecio <= 0) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Precio invalido. Ingrese un monto mayor a 0: ";
    cin >> nuevoPrecio;
  }

  reg.setPrecioVenta(nuevoPrecio);
  if (archivo.guardar(reg, pos)) {
    cout << "Precio modificado con exito." << endl;
  } else {
    cout << "No se pudo modificar el vehiculo." << endl;
  }
}

// Si soloDisponibles es true, muestra solo las unidades disponibles
void listarVehiculos(bool soloDisponibles) {
  ArchivoVehiculo archivo;
  int cant = archivo.contarRegistros();
  int mostrados = 0;

  for (int i = 0; i < cant; i++) {
    Vehiculo reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      if (soloDisponibles == false || reg.getDisponible() == true) {
        reg.mostrar();
        cout << endl;
        mostrados++;
      }
    }
  }
  if (mostrados == 0) {
    cout << "No hay vehiculos para mostrar." << endl;
  }
}

// criterio 1: ordenado por marca y modelo - criterio 2: ordenado por precio
void listarVehiculosOrdenados(int criterio) {
  ArchivoVehiculo archivo;
  int total = archivo.contarRegistros();
  int cant = 0;

  for (int i = 0; i < total; i++) {
    Vehiculo reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      cant++;
    }
  }
  if (cant == 0) {
    cout << "No hay vehiculos para mostrar." << endl;
    return;
  }

  Vehiculo *vec = new Vehiculo[cant];
  if (vec == nullptr) {
    cout << "No se pudo asignar memoria." << endl;
    return;
  }

  int j = 0;
  for (int i = 0; i < total; i++) {
    Vehiculo reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      vec[j] = reg;
      j++;
    }
  }

  // ordenamiento burbuja
  for (int i = 0; i < cant - 1; i++) {
    for (j = 0; j < cant - 1 - i; j++) {
      bool cambiar = false;
      if (criterio == 1) {
        int comparacion = strcmp(vec[j].getMarca(), vec[j + 1].getMarca());
        if (comparacion == 0) {
          comparacion = strcmp(vec[j].getModelo(), vec[j + 1].getModelo());
        }
        if (comparacion > 0) {
          cambiar = true;
        }
      } else {
        if (vec[j].getPrecioVenta() > vec[j + 1].getPrecioVenta()) {
          cambiar = true;
        }
      }
      if (cambiar == true) {
        Vehiculo aux = vec[j];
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

void consultarVehiculo() {
  ArchivoVehiculo archivo;
  char patente[10];

  cout << "Patente: ";
  cin >> patente;

  int pos = archivo.buscarPorPatente(patente);
  if (pos == -1) {
    cout << "No existe un vehiculo con esa patente." << endl;
  } else {
    Vehiculo reg = archivo.leer(pos);
    reg.mostrar();
  }
}

void filtrarVehiculosDisponibles() {
  ArchivoVehiculo archivo;
  int criterio;

  cout << "Filtrar disponibles por:" << endl;
  cout << "1. Marca" << endl;
  cout << "2. Tipo de vehiculo" << endl;
  cout << "3. Rango de precio" << endl;
  cout << "4. Rango de kilometros" << endl;
  cout << "Opcion: ";
  cin >> criterio;
  if (cin.fail()) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Opcion invalida." << endl;
    return;
  }

  char texto[30];
  float precioMin = 0, precioMax = 0;
  int kmMin = 0, kmMax = 0;

  if (criterio == 1) {
    cout << "Ingrese la marca: ";
    cin.ignore();
    cin.getline(texto, 30);
  } else if (criterio == 2) {
    int opTipo;
    cout << "Tipo (1: Auto, 2: Camioneta, 3: SUV, 4: Utilitario, 5: Moto, 6: Coupe): ";
    cin >> opTipo;
    while (cin.fail() || opTipo < 1 || opTipo > 6) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Ingrese un numero del 1 al 6: ";
      cin >> opTipo;
    }
    switch (opTipo) {
      case 1: strcpy(texto, "Auto"); break;
      case 2: strcpy(texto, "Camioneta"); break;
      case 3: strcpy(texto, "SUV"); break;
      case 4: strcpy(texto, "Utilitario"); break;
      case 5: strcpy(texto, "Moto"); break;
      case 6: strcpy(texto, "Coupe"); break;
    }
  } else if (criterio == 3) {
    cout << "Precio minimo: ";
    cin >> precioMin;
    while (cin.fail() || precioMin < 0) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Ingrese un monto mayor o igual a 0: ";
      cin >> precioMin;
    }
    cout << "Precio maximo: ";
    cin >> precioMax;
    while (cin.fail() || precioMax < precioMin) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "El maximo debe ser mayor o igual al minimo: ";
      cin >> precioMax;
    }
  } else if (criterio == 4) {
    cout << "Kilometros minimos: ";
    cin >> kmMin;
    while (cin.fail() || kmMin < 0) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Ingrese un valor mayor o igual a 0: ";
      cin >> kmMin;
    }
    cout << "Kilometros maximos: ";
    cin >> kmMax;
    while (cin.fail() || kmMax < kmMin) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "El maximo debe ser mayor o igual al minimo: ";
      cin >> kmMax;
    }
  } else {
    cout << "Opcion invalida." << endl;
    return;
  }

  int cant = archivo.contarRegistros();
  int mostrados = 0;
  cout << endl;

  for (int i = 0; i < cant; i++) {
    Vehiculo reg = archivo.leer(i);
    if (reg.getEstado() == true && reg.getDisponible() == true) {
      bool coincide = false;
      if (criterio == 1 && strcmp(reg.getMarca(), texto) == 0) {
        coincide = true;
      } else if (criterio == 2 && strcmp(reg.getTipo(), texto) == 0) {
        coincide = true;
      } else if (criterio == 3 && reg.getPrecioVenta() >= precioMin && reg.getPrecioVenta() <= precioMax) {
        coincide = true;
      } else if (criterio == 4 && reg.getKilometros() >= kmMin && reg.getKilometros() <= kmMax) {
        coincide = true;
      }

      if (coincide == true) {
        reg.mostrar();
        cout << endl;
        mostrados++;
      }
    }
  }

  if (mostrados == 0) {
    cout << "No se encontraron vehiculos disponibles con ese criterio." << endl;
  }
}

void menuVehiculos() {
  int op = -1;
  while (op != 0) {
    cout << endl << "--- VEHICULOS ---" << endl;
    cout << "1. Alta de vehiculo" << endl;
    cout << "2. Baja de vehiculo" << endl;
    cout << "3. Listar vehiculos" << endl;
    cout << "4. Listar vehiculos disponibles" << endl;
    cout << "5. Listar por marca y modelo" << endl;
    cout << "6. Listar por precio de venta" << endl;
    cout << "7. Consultar por patente" << endl;
    cout << "8. Modificar precio de vehiculo" << endl;
    cout << "9. Filtrar vehiculos disponibles" << endl;
    cout << "0. Volver" << endl;
    cout << "Opcion: ";
    op = leerEntero();
    cout << endl;

    if (op == 1) altaVehiculo();
    else if (op == 2) bajaVehiculo();
    else if (op == 3) listarVehiculos(false);
    else if (op == 4) listarVehiculos(true);
    else if (op == 5) listarVehiculosOrdenados(1);
    else if (op == 6) listarVehiculosOrdenados(2);
    else if (op == 7) consultarVehiculo();
    else if (op == 8) modificarVehiculo();
    else if (op == 9) filtrarVehiculosDisponibles();

    if (op != 0) {
      pausar();
    }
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

  cout << endl;
  reg.mostrar();
  cout << endl;

  if (confirmar("Confirma el alta de este cliente?") == false) {
    cout << "Alta cancelada." << endl;
    return;
  }

  if (archivo.guardar(reg)) {
    cout << "Cliente guardado con ID " << reg.getId() << endl;
  } else {
    cout << "No se pudo guardar el cliente." << endl;
  }
}

void bajaCliente() {
  ArchivoCliente archivo;
  int id;

  cout << "ID del cliente a dar de baja: ";
  id = leerEntero();

  int pos = archivo.buscarPorId(id);
  if (pos == -1) {
    cout << "No existe el cliente." << endl;
    return;
  }

  Cliente reg = archivo.leer(pos);

  cout << endl;
  reg.mostrar();
  cout << endl;

  if (confirmar("Confirma la baja de este cliente?")) {
    reg.setEstado(false);
    if (archivo.guardar(reg, pos)) {
      cout << "Cliente dado de baja." << endl;
    } else {
      cout << "No se pudo dar de baja." << endl;
    }
  } else {
    cout << "Baja cancelada." << endl;
  }
}

void modificarCliente() {
  ArchivoCliente archivo;
  int id;

  cout << "ID del cliente a modificar: ";
  id = leerEntero();

  int pos = archivo.buscarPorId(id);
  if (pos == -1) {
    cout << "No existe el cliente." << endl;
    return;
  }

  Cliente reg = archivo.leer(pos);
  if (reg.getEstado() == false) {
    cout << "El cliente esta dado de baja." << endl;
    return;
  }

  char tel[20], mail[50];
  cout << "Telefono actual: " << reg.getTelefono() << endl;
  cout << "Nuevo telefono: ";
  cin.ignore();
  cin.getline(tel, 20);

  cout << "Email actual: " << reg.getEmail() << endl;
  cout << "Nuevo email: ";
  cin.getline(mail, 50);

  reg.setTelefono(tel);
  reg.setEmail(mail);
  if (archivo.guardar(reg, pos)) {
    cout << "Cliente modificado con exito." << endl;
  } else {
    cout << "No se pudo modificar el cliente." << endl;
  }
}

// Listado ordenado alfabeticamente por apellido
void listarClientes() {
  ArchivoCliente archivo;
  int total = archivo.contarRegistros();
  int cant = 0;

  for (int i = 0; i < total; i++) {
    Cliente reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      cant++;
    }
  }
  if (cant == 0) {
    cout << "No hay clientes para mostrar." << endl;
    return;
  }

  Cliente *vec = new Cliente[cant];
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

  // ordenamiento burbuja por apellido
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
  cin >> dni;

  int pos = archivo.buscarPorDni(dni);
  if (pos == -1) {
    cout << "No existe un cliente con ese DNI/CUIT." << endl;
  } else {
    Cliente reg = archivo.leer(pos);
    reg.mostrar();
  }
}

void menuClientes() {
  int op = -1;
  while (op != 0) {
    cout << endl << "--- CLIENTES ---" << endl;
    cout << "1. Alta de cliente" << endl;
    cout << "2. Baja de cliente" << endl;
    cout << "3. Listar clientes (por apellido)" << endl;
    cout << "4. Consultar por DNI/CUIT" << endl;
    cout << "5. Modificar datos de contacto" << endl;
    cout << "0. Volver" << endl;
    cout << "Opcion: ";
    op = leerEntero();
    cout << endl;

    if (op == 1) altaCliente();
    else if (op == 2) bajaCliente();
    else if (op == 3) listarClientes();
    else if (op == 4) consultarCliente();
    else if (op == 5) modificarCliente();

    if (op != 0) {
      pausar();
    }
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

void bajaVendedor() {
  ArchivoVendedor archivo;
  int id;

  cout << "Legajo del vendedor a dar de baja: ";
  id = leerEntero();

  int pos = archivo.buscarPorId(id);
  if (pos == -1) {
    cout << "No existe el vendedor." << endl;
    return;
  }

  Vendedor reg = archivo.leer(pos);

  cout << endl;
  reg.mostrar();
  cout << endl;

  if (confirmar("Confirma la baja de este vendedor?")) {
    reg.setEstado(false);
    if (archivo.guardar(reg, pos)) {
      cout << "Vendedor dado de baja." << endl;
    } else {
      cout << "No se pudo dar de baja." << endl;
    }
  } else {
    cout << "Baja cancelada." << endl;
  }
}

void modificarVendedor() {
  ArchivoVendedor archivo;
  int id;

  cout << "Legajo del vendedor a modificar: ";
  id = leerEntero();

  int pos = archivo.buscarPorId(id);
  if (pos == -1) {
    cout << "No existe el vendedor." << endl;
    return;
  }

  Vendedor reg = archivo.leer(pos);
  if (reg.getEstado() == false) {
    cout << "El vendedor esta dado de baja." << endl;
    return;
  }

  float nuevaComision;
  cout << "Comision actual: " << reg.getPorcentajeComision() << "%" << endl;
  cout << "Nuevo porcentaje de comision: ";
  cin >> nuevaComision;
  while (cin.fail() || nuevaComision < 0 || nuevaComision >= 100) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Comision invalida. Ingrese un valor entre 0 y menor a 100: ";
    cin >> nuevaComision;
  }

  reg.setPorcentajeComision(nuevaComision);
  if (archivo.guardar(reg, pos)) {
    cout << "Comision modificada con exito." << endl;
  } else {
    cout << "No se pudo modificar el vendedor." << endl;
  }
}

// criterio 1: ordenado por apellido - criterio 2: ordenado por fecha de ingreso
void listarVendedores(int criterio) {
  ArchivoVendedor archivo;
  int total = archivo.contarRegistros();
  int cant = 0;

  for (int i = 0; i < total; i++) {
    Vendedor reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      cant++;
    }
  }
  if (cant == 0) {
    cout << "No hay vendedores para mostrar." << endl;
    return;
  }

  Vendedor *vec = new Vendedor[cant];
  if (vec == nullptr) {
    cout << "No se pudo asignar memoria." << endl;
    return;
  }

  int j = 0;
  for (int i = 0; i < total; i++) {
    Vendedor reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      vec[j] = reg;
      j++;
    }
  }

  // ordenamiento burbuja
  for (int i = 0; i < cant - 1; i++) {
    for (j = 0; j < cant - 1 - i; j++) {
      bool cambiar = false;
      if (criterio == 1) {
        if (strcmp(vec[j].getApellido(), vec[j + 1].getApellido()) > 0) {
          cambiar = true;
        }
      } else {
        // el que ingreso primero (fecha menor) va primero
        if (fechaNum(vec[j].getFechaIngreso()) > fechaNum(vec[j + 1].getFechaIngreso())) {
          cambiar = true;
        }
      }
      if (cambiar == true) {
        Vendedor aux = vec[j];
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

void menuVendedores() {
  int op = -1;
  while (op != 0) {
    cout << endl << "--- VENDEDORES ---" << endl;
    cout << "1. Alta de vendedor" << endl;
    cout << "2. Baja de vendedor" << endl;
    cout << "3. Listar por apellido" << endl;
    cout << "4. Listar por antiguedad" << endl;
    cout << "5. Modificar porcentaje de comision" << endl;
    cout << "0. Volver" << endl;
    cout << "Opcion: ";
    op = leerEntero();
    cout << endl;

    if (op == 1) altaVendedor();
    else if (op == 2) bajaVendedor();
    else if (op == 3) listarVendedores(1);
    else if (op == 4) listarVendedores(2);
    else if (op == 5) modificarVendedor();

    if (op != 0) {
      pausar();
    }
  }
}

/* ===================== VENTAS ===================== */

void registrarVenta() {
  ArchivoVehiculo archVeh;
  ArchivoCliente archCli;
  ArchivoVendedor archVen;
  ArchivoVenta archVenta;
  char patente[10];
  char dni[15];
  int legajo;

  // Vehiculo: se busca por patente y tiene que estar disponible
  cout << "Patente del vehiculo: ";
  cin >> patente;
  int posVeh = archVeh.buscarPorPatente(patente);
  if (posVeh == -1) {
    cout << "No existe el vehiculo." << endl;
    return;
  }
  Vehiculo veh = archVeh.leer(posVeh);
  if (veh.getDisponible() == false) {
    cout << "El vehiculo no esta disponible." << endl;
    return;
  }

  // Cliente: se busca por DNI/CUIT
  cout << "DNI o CUIT del cliente: ";
  cin >> dni;
  int posCli = archCli.buscarPorDni(dni);
  if (posCli == -1) {
    cout << "No existe el cliente. Primero hay que darlo de alta." << endl;
    return;
  }
  Cliente cli = archCli.leer(posCli);

  // Vendedor: se busca por legajo
  cout << "Legajo del vendedor: ";
  legajo = leerEntero();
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
    // el vehiculo pasa a "no disponible"
    veh.setDisponible(false);
    archVeh.guardar(veh, posVeh);
    cout << "Venta registrada con ID " << venta.getIdVenta() << endl;
  } else {
    cout << "No se pudo registrar la venta." << endl;
  }
}

// Historico de ventas ordenado cronologicamente
void listarVentas() {
  ArchivoVenta archivo;
  int total = archivo.contarRegistros();
  int cant = 0;

  for (int i = 0; i < total; i++) {
    Venta reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      cant++;
    }
  }
  if (cant == 0) {
    cout << "No hay ventas para mostrar." << endl;
    return;
  }

  Venta *vec = new Venta[cant];
  if (vec == nullptr) {
    cout << "No se pudo asignar memoria." << endl;
    return;
  }

  int j = 0;
  for (int i = 0; i < total; i++) {
    Venta reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      vec[j] = reg;
      j++;
    }
  }

  // ordenamiento burbuja por fecha
  for (int i = 0; i < cant - 1; i++) {
    for (j = 0; j < cant - 1 - i; j++) {
      if (fechaNum(vec[j].getFechaVenta()) > fechaNum(vec[j + 1].getFechaVenta())) {
        Venta aux = vec[j];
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

void consultarVentasPorVendedor() {
  ArchivoVendedor archVen;
  ArchivoVenta archivo;
  int legajo;

  cout << "Legajo del vendedor: ";
  legajo = leerEntero();

  int posVen = archVen.buscarPorId(legajo);
  if (posVen == -1) {
    cout << "No existe el vendedor." << endl;
    return;
  }

  int cant = archivo.contarRegistros();
  int cont = 0;
  float acu = 0;

  for (int i = 0; i < cant; i++) {
    Venta reg = archivo.leer(i);
    if (reg.getEstado() == true && reg.getIdVendedor() == legajo) {
      reg.mostrar();
      cout << endl;
      cont++;
      acu += reg.getPrecioFinal();
    }
  }
  cout << "Cantidad de ventas: " << cont << " | Total: $" << acu << endl;
}

void consultarVentasPorCliente() {
  ArchivoCliente archCli;
  ArchivoVenta archivo;
  char dni[15];

  cout << "DNI o CUIT del cliente: ";
  cin >> dni;

  int posCli = archCli.buscarPorDni(dni);
  if (posCli == -1) {
    cout << "No existe el cliente." << endl;
    return;
  }
  Cliente cli = archCli.leer(posCli);

  int cant = archivo.contarRegistros();
  int cont = 0;
  float acu = 0;

  for (int i = 0; i < cant; i++) {
    Venta reg = archivo.leer(i);
    if (reg.getEstado() == true && reg.getIdCliente() == cli.getId()) {
      reg.mostrar();
      cout << endl;
      cont++;
      acu += reg.getPrecioFinal();
    }
  }
  cout << "Cantidad de compras: " << cont << " | Total: $" << acu << endl;
}

void consultarVentasPorFechas() {
  ArchivoVenta archivo;
  int d, m, a;

  cout << "Fecha desde (dia mes anio): ";
  cin >> d >> m >> a;
  while (cin.fail() || !Fecha::EsValida(d, m, a)) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Fecha invalida o futura. Ingrese nuevamente (dia mes anio): ";
    cin >> d >> m >> a;
  }
  Fecha desde(d, m, a);

  cout << "Fecha hasta (dia mes anio): ";
  cin >> d >> m >> a;
  while (cin.fail() || !Fecha::EsValida(d, m, a)) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Fecha invalida o futura. Ingrese nuevamente (dia mes anio): ";
    cin >> d >> m >> a;
  }
  Fecha hasta(d, m, a);

  int cant = archivo.contarRegistros();
  int cont = 0;
  float acu = 0;

  for (int i = 0; i < cant; i++) {
    Venta reg = archivo.leer(i);
    int fecha = fechaNum(reg.getFechaVenta());
    if (reg.getEstado() == true && fecha >= fechaNum(desde) && fecha <= fechaNum(hasta)) {
      reg.mostrar();
      cout << endl;
      cont++;
      acu += reg.getPrecioFinal();
    }
  }
  cout << "Cantidad de ventas: " << cont << " | Total: $" << acu << endl;
}

void menuVentas() {
  int op = -1;
  while (op != 0) {
    cout << endl << "--- VENTAS ---" << endl;
    cout << "1. Registrar venta" << endl;
    cout << "2. Listar ventas (por fecha)" << endl;
    cout << "3. Consultar ventas por vendedor" << endl;
    cout << "4. Consultar ventas por cliente" << endl;
    cout << "5. Consultar ventas por rango de fechas" << endl;
    cout << "0. Volver" << endl;
    cout << "Opcion: ";
    op = leerEntero();
    cout << endl;

    if (op == 1) registrarVenta();
    else if (op == 2) listarVentas();
    else if (op == 3) consultarVentasPorVendedor();
    else if (op == 4) consultarVentasPorCliente();
    else if (op == 5) consultarVentasPorFechas();

    if (op != 0) {
      pausar();
    }
  }
}

/* ===================== INFORMES ===================== */

// Total facturado en un anio, o en un mes de ese anio (bruto y neto)
void informeRecaudacion() {
  ArchivoVenta archivo;
  ArchivoVendedor archVen;
  int anio, mes;

  cout << "Anio: ";
  cin >> anio;
  while (cin.fail() || anio < 1900 || anio > Fecha::obtenerFechaActual().getAnio()) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Anio invalido. Ingrese nuevamente: ";
    cin >> anio;
  }

  cout << "Mes (0 para todo el anio): ";
  cin >> mes;
  while (cin.fail() || mes < 0 || mes > 12) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Mes invalido. Ingrese un valor entre 0 y 12: ";
    cin >> mes;
  }

  float totalBruto = 0;
  float totalComisiones = 0;
  int cont = 0;
  int cant = archivo.contarRegistros();

  for (int i = 0; i < cant; i++) {
    Venta reg = archivo.leer(i);
    if (reg.getEstado() == true && reg.getFechaVenta().getAnio() == anio) {
      if (mes == 0 || reg.getFechaVenta().getMes() == mes) {
        float monto = reg.getPrecioFinal();
        totalBruto += monto;

        int posVen = archVen.buscarPorId(reg.getIdVendedor());
        if (posVen != -1) {
          Vendedor ven = archVen.leer(posVen);
          totalComisiones += monto * ven.getPorcentajeComision() / 100;
        }
        cont++;
      }
    }
  }

  float totalNeto = totalBruto - totalComisiones;

  cout << endl;
  if (mes == 0) {
    cout << "RECAUDACION ANUAL " << anio << endl;
  } else {
    cout << "RECAUDACION MENSUAL " << mes << "/" << anio << endl;
  }
  cout << "Ventas: " << cont << endl;
  cout << "Recaudacion bruta: $" << totalBruto << endl;
  cout << "Comisiones: -$" << totalComisiones << endl;
  cout << "Recaudacion neta: $" << totalNeto << endl;
}

// Cantidad de vehiculos vendidos y dinero recaudado por cada vendedor en un anio
void informeVentasPorVendedor() {
  ArchivoVendedor archVen;
  ArchivoVenta archVta;
  int anio;

  cout << "Anio: ";
  cin >> anio;
  while (cin.fail() || anio < 1900 || anio > Fecha::obtenerFechaActual().getAnio()) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Anio invalido. Ingrese nuevamente: ";
    cin >> anio;
  }

  cout << endl << "VENTAS POR VENDEDOR ENTRE 01/01/" << anio << " AL 31/12/" << anio << endl;

  int cantVen = archVen.contarRegistros();
  int cantVta = archVta.contarRegistros();

  for (int i = 0; i < cantVen; i++) {
    Vendedor ven = archVen.leer(i);
    if (ven.getEstado() == true) {
      int cantidad = 0;
      float acu = 0;

      for (int j = 0; j < cantVta; j++) {
        Venta venta = archVta.leer(j);
        if (venta.getEstado() == true && venta.getIdVendedor() == ven.getId()
            && venta.getFechaVenta().getAnio() == anio) {
          cantidad++;
          acu += venta.getPrecioFinal();
        }
      }

      cout << ven.getApellido() << ", " << ven.getNombre()
           << " | Vehiculos vendidos: " << cantidad
           << " | Recaudacion: $" << acu << endl;
    }
  }
}

// Agrupa las ventas por tipo de vehiculo y las ordena de mayor a menor
void informeTiposMasVendidos() {
  ArchivoVenta archVta;
  ArchivoVehiculo archVeh;

  char tipos[50][20];   // tipos distintos encontrados
  int cantidades[50];   // ventas de cada tipo
  int n = 0;            // cantidad de tipos encontrados

  int cantVta = archVta.contarRegistros();
  for (int i = 0; i < cantVta; i++) {
    Venta venta = archVta.leer(i);
    if (venta.getEstado() == false) {
      continue;
    }

    int posVeh = archVeh.buscarPorId(venta.getIdVehiculo());
    if (posVeh == -1) {
      continue;
    }
    Vehiculo veh = archVeh.leer(posVeh);

    // busco si el tipo ya esta en la lista
    int k = 0;
    while (k < n && strcmp(tipos[k], veh.getTipo()) != 0) {
      k++;
    }
    if (k == n) {
      strcpy(tipos[n], veh.getTipo());
      cantidades[n] = 0;
      n++;
    }
    cantidades[k]++;
  }

  if (n == 0) {
    cout << "No hay ventas registradas." << endl;
    return;
  }

  // ordenamiento burbuja de mayor a menor cantidad
  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - 1 - i; j++) {
      if (cantidades[j] < cantidades[j + 1]) {
        char auxTipo[20];
        strcpy(auxTipo, tipos[j]);
        strcpy(tipos[j], tipos[j + 1]);
        strcpy(tipos[j + 1], auxTipo);

        int auxCant = cantidades[j];
        cantidades[j] = cantidades[j + 1];
        cantidades[j + 1] = auxCant;
      }
    }
  }

  cout << endl << "TIPOS DE VEHICULOS MAS VENDIDOS" << endl;
  for (int i = 0; i < n; i++) {
    cout << i + 1 << ". " << tipos[i] << " | Ventas: " << cantidades[i] << endl;
  }
}

// Comisiones que debe cobrar cada vendedor en un mes y anio
void informeComisiones() {
  ArchivoVendedor archivo;
  int mes, anio;

  cout << "Mes: ";
  cin >> mes;
  while (cin.fail() || mes < 1 || mes > 12) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Mes invalido. Ingrese un valor entre 1 y 12: ";
    cin >> mes;
  }

  cout << "Anio: ";
  cin >> anio;
  while (cin.fail() || anio < 1900 || anio > Fecha::obtenerFechaActual().getAnio()) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Anio invalido. Ingrese nuevamente: ";
    cin >> anio;
  }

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
    cout << "1. Recaudacion mensual/anual" << endl;
    cout << "2. Ventas por vendedor" << endl;
    cout << "3. Tipos de vehiculos mas vendidos" << endl;
    cout << "4. Comisiones mensuales a pagar" << endl;
    cout << "0. Volver" << endl;
    cout << "Opcion: ";
    op = leerEntero();
    cout << endl;

    if (op == 1) informeRecaudacion();
    else if (op == 2) informeVentasPorVendedor();
    else if (op == 3) informeTiposMasVendidos();
    else if (op == 4) informeComisiones();

    if (op != 0) {
      pausar();
    }
  }
}

/* ===================== CONFIGURACION ===================== */

// Deja un archivo vacio (si no existe, lo crea)
void vaciarArchivo(const char* nombre) {
  FILE *p = fopen(nombre, "wb");
  if (p != NULL) {
    fclose(p);
  }
}

bool existeArchivo(const char* nombre) {
  FILE *p = fopen(nombre, "rb");
  if (p == NULL) {
    return false;
  }
  fclose(p);
  return true;
}

// Cada funcion copia todos los registros de un archivo a otro.
// Sirven tanto para el backup (.dat -> .bkp) como para restaurar (.bkp -> .dat).
void copiarVehiculos(const char* origen, const char* destino) {
  ArchivoVehiculo archOrigen(origen);
  ArchivoVehiculo archDestino(destino);

  vaciarArchivo(destino);
  int cant = archOrigen.contarRegistros();
  for (int i = 0; i < cant; i++) {
    Vehiculo reg = archOrigen.leer(i);
    archDestino.guardar(reg);
  }
}

void copiarClientes(const char* origen, const char* destino) {
  ArchivoCliente archOrigen(origen);
  ArchivoCliente archDestino(destino);

  vaciarArchivo(destino);
  int cant = archOrigen.contarRegistros();
  for (int i = 0; i < cant; i++) {
    Cliente reg = archOrigen.leer(i);
    archDestino.guardar(reg);
  }
}

void copiarVendedores(const char* origen, const char* destino) {
  ArchivoVendedor archOrigen(origen);
  ArchivoVendedor archDestino(destino);

  vaciarArchivo(destino);
  int cant = archOrigen.contarRegistros();
  for (int i = 0; i < cant; i++) {
    Vendedor reg = archOrigen.leer(i);
    archDestino.guardar(reg);
  }
}

void copiarVentas(const char* origen, const char* destino) {
  ArchivoVenta archOrigen(origen);
  ArchivoVenta archDestino(destino);

  vaciarArchivo(destino);
  int cant = archOrigen.contarRegistros();
  for (int i = 0; i < cant; i++) {
    Venta reg = archOrigen.leer(i);
    archDestino.guardar(reg);
  }
}

void hacerBackup() {
  copiarVehiculos("Vehiculos.dat", "Vehiculos.bkp");
  copiarClientes("Clientes.dat", "Clientes.bkp");
  copiarVendedores("Vendedores.dat", "Vendedores.bkp");
  copiarVentas("Ventas.dat", "Ventas.bkp");
  cout << "Copia de seguridad realizada." << endl;
}

void restaurarBackup() {
  if (existeArchivo("Vehiculos.bkp") == false || existeArchivo("Clientes.bkp") == false
      || existeArchivo("Vendedores.bkp") == false || existeArchivo("Ventas.bkp") == false) {
    cout << "No hay una copia de seguridad completa. Hay que hacer el backup primero." << endl;
    return;
  }

  cout << "Se van a reemplazar los datos actuales por los de la copia." << endl;
  if (confirmar("Desea continuar?") == false) {
    cout << "Restauracion cancelada." << endl;
    return;
  }

  copiarVehiculos("Vehiculos.bkp", "Vehiculos.dat");
  copiarClientes("Clientes.bkp", "Clientes.dat");
  copiarVendedores("Vendedores.bkp", "Vendedores.dat");
  copiarVentas("Ventas.bkp", "Ventas.dat");
  cout << "Copia de seguridad restaurada." << endl;
}

// Exportacion a CSV: archivos de texto con los campos separados por comas
void exportarVehiculos() {
  ArchivoVehiculo archivo;
  FILE *p = fopen("Vehiculos.csv", "w");
  if (p == NULL) {
    cout << "No se pudo crear Vehiculos.csv" << endl;
    return;
  }

  fprintf(p, "idVehiculo,patente,marca,modelo,anio,tipo,estadoVehiculo,kilometros,precioVenta,disponible\n");
  int cant = archivo.contarRegistros();
  for (int i = 0; i < cant; i++) {
    Vehiculo reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      fprintf(p, "%d,%s,%s,%s,%d,%s,%d,%d,%.2f,%d\n", reg.getIdVehiculo(), reg.getPatente(),
              reg.getMarca(), reg.getModelo(), reg.getAnio(), reg.getTipo(),
              reg.getEstadoVehiculo(), reg.getKilometros(), reg.getPrecioVenta(), reg.getDisponible());
    }
  }
  fclose(p);
  cout << "Vehiculos.csv generado." << endl;
}

void exportarClientes() {
  ArchivoCliente archivo;
  FILE *p = fopen("Clientes.csv", "w");
  if (p == NULL) {
    cout << "No se pudo crear Clientes.csv" << endl;
    return;
  }

  fprintf(p, "idCliente,dniCuit,apellido,nombre,direccion,telefono,email\n");
  int cant = archivo.contarRegistros();
  for (int i = 0; i < cant; i++) {
    Cliente reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      // la direccion va entre comillas porque puede tener comas
      fprintf(p, "%d,%s,%s,%s,\"%s\",%s,%s\n", reg.getId(), reg.getDniCuit(), reg.getApellido(),
              reg.getNombre(), reg.getDireccion(), reg.getTelefono(), reg.getEmail());
    }
  }
  fclose(p);
  cout << "Clientes.csv generado." << endl;
}

void exportarVendedores() {
  ArchivoVendedor archivo;
  FILE *p = fopen("Vendedores.csv", "w");
  if (p == NULL) {
    cout << "No se pudo crear Vendedores.csv" << endl;
    return;
  }

  fprintf(p, "idVendedor,apellido,nombre,fechaIngreso,porcentajeComision\n");
  int cant = archivo.contarRegistros();
  for (int i = 0; i < cant; i++) {
    Vendedor reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      Fecha f = reg.getFechaIngreso();
      fprintf(p, "%d,%s,%s,%d/%d/%d,%.2f\n", reg.getId(), reg.getApellido(), reg.getNombre(),
              f.getDia(), f.getMes(), f.getAnio(), reg.getPorcentajeComision());
    }
  }
  fclose(p);
  cout << "Vendedores.csv generado." << endl;
}

void exportarVentas() {
  ArchivoVenta archivo;
  FILE *p = fopen("Ventas.csv", "w");
  if (p == NULL) {
    cout << "No se pudo crear Ventas.csv" << endl;
    return;
  }

  fprintf(p, "idVenta,idVehiculo,idCliente,idVendedor,fechaVenta,precioFinal\n");
  int cant = archivo.contarRegistros();
  for (int i = 0; i < cant; i++) {
    Venta reg = archivo.leer(i);
    if (reg.getEstado() == true) {
      Fecha f = reg.getFechaVenta();
      fprintf(p, "%d,%d,%d,%d,%d/%d/%d,%.2f\n", reg.getIdVenta(), reg.getIdVehiculo(),
              reg.getIdCliente(), reg.getIdVendedor(), f.getDia(), f.getMes(), f.getAnio(),
              reg.getPrecioFinal());
    }
  }
  fclose(p);
  cout << "Ventas.csv generado." << endl;
}

void exportarCSV() {
  exportarVehiculos();
  exportarClientes();
  exportarVendedores();
  exportarVentas();
}

void menuConfiguracion() {
  int op = -1;
  while (op != 0) {
    cout << endl << "--- CONFIGURACION ---" << endl;
    cout << "1. Copia de seguridad" << endl;
    cout << "2. Restaurar copia de seguridad" << endl;
    cout << "3. Exportar a CSV" << endl;
    cout << "0. Volver" << endl;
    cout << "Opcion: ";
    op = leerEntero();
    cout << endl;

    if (op == 1) hacerBackup();
    else if (op == 2) restaurarBackup();
    else if (op == 3) exportarCSV();

    if (op != 0) {
      pausar();
    }
  }
}

/* ===================== MENU PRINCIPAL ===================== */

int main() {
  // para que los montos grandes se vean como 24000000.00 y no como 2.4e+07
  cout << fixed;
  cout.precision(2);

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

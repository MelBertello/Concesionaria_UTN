#ifndef ARCHIVOVEHICULO_H_INCLUDED
#define ARCHIVOVEHICULO_H_INCLUDED
#pragma once
#include "Vehiculo.h"

class ArchivoVehiculo {
private:
    char nombreArchivo[30];

public:
    ArchivoVehiculo(const char* n = "Vehiculos.dat");
    bool guardar(Vehiculo reg);
    bool guardar (Vehiculo reg, int pos);
    int buscarPorId(int id);
    int buscarPorPatente(const char* patente);
    Vehiculo leer(int pos);
    int contarRegistros();


};


#endif // ARCHIVOVEHICULO_H_INCLUDED

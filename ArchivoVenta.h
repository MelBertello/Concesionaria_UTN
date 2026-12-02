#ifndef ARCHIVOVENTA_H_INCLUDED
#define ARCHIVOVENTA_H_INCLUDED
#pragma once
#include "Venta.h"

class ArchivoVenta {
private:
    char nombreArchivo[30];

public:
    ArchivoVenta(const char* n = "Ventas.dat");
    bool guardar(Venta reg);
    bool guardar(Venta reg, int pos);
    int buscarPorId(int id);
    Venta leer(int pos);
    int contarRegistros();
};


#endif // ARCHIVOVENTA_H_INCLUDED

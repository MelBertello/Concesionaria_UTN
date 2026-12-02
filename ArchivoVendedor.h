#ifndef ARCHIVOVENDEDOR_H_INCLUDED
#define ARCHIVOVENDEDOR_H_INCLUDED
#pragma once
#include "Vendedor.h"

class ArchivoVendedor {
private:
    char nombreArchivo[30];

public:
    ArchivoVendedor(const char* n = "Vendedores.dat");
    bool guardar(Vendedor reg);
    bool guardar(Vendedor reg, int pos);
    int buscarPorId(int id);
    Vendedor leer(int pos);
    int contarRegistros();
};


#endif // ARCHIVOVENDEDOR_H_INCLUDED

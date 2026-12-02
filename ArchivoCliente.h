#ifndef ARCHIVOCLIENTE_H_INCLUDED
#define ARCHIVOCLIENTE_H_INCLUDED
#pragma once
#include "Cliente.h"

class ArchivoCliente {
private:
    char nombreArchivo[30];

public:
    ArchivoCliente(const char* n = "Clientes.dat");
    bool guardar(Cliente reg);
    bool guardar(Cliente reg, int pos);
    int buscarPorId(int id);
    int buscarPorDni(const char* dni);
    Cliente leer(int pos);
    int contarRegistros();
};

#endif // ARCHIVOCLIENTE_H_INCLUDED

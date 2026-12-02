#include "ArchivoCliente.h"
#include <cstdio>
#include <cstring>

ArchivoCliente::ArchivoCliente(const char* n) {
    strcpy(nombreArchivo, n);
}

bool ArchivoCliente::guardar(Cliente reg) {
    FILE* p = fopen(nombreArchivo, "ab");
    if (p == nullptr) return false;
    bool ok = fwrite(&reg, sizeof(Cliente), 1, p);
    fclose(p);
    return ok;
}

bool ArchivoCliente::guardar(Cliente reg, int pos) {
    FILE* p = fopen(nombreArchivo, "rb+");
    if (p == nullptr) return false;
    fseek(p, pos * sizeof(Cliente), SEEK_SET);
    bool ok = fwrite(&reg, sizeof(Cliente), 1, p);
    fclose(p);
    return ok;
}

int ArchivoCliente::buscarPorId(int id) {
    int cant = contarRegistros();
    for (int i = 0; i < cant; i++) {
        Cliente reg = leer(i);
        if (reg.getEstado() == true && reg.getId() == id) {
            return i;
        }
    }
    return -1;
}

int ArchivoCliente::buscarPorDni(const char* dni) {
    int cant = contarRegistros();
    for (int i = 0; i < cant; i++) {
        Cliente reg = leer(i);
        if (reg.getEstado() == true && strcmp(reg.getDniCuit(), dni) == 0) {
            return i;
        }
    }
    return -1;
}

Cliente ArchivoCliente::leer(int pos) {
    Cliente reg;
    FILE* p = fopen(nombreArchivo, "rb");
    if (p == nullptr) return reg;
    fseek(p, pos * sizeof(Cliente), SEEK_SET);
    fread(&reg, sizeof(Cliente), 1, p);
    fclose(p);
    return reg;
}

int ArchivoCliente::contarRegistros() {
    FILE* p = fopen(nombreArchivo, "rb");
    if (p == nullptr) return 0;
    fseek(p, 0, SEEK_END);
    int bytes = ftell(p);
    fclose(p);
    return bytes / sizeof(Cliente);
}

#include "ArchivoVendedor.h"
#include <cstdio>
#include <cstring>

ArchivoVendedor::ArchivoVendedor(const char* n) {
    strcpy(nombreArchivo, n);
}

bool ArchivoVendedor::guardar(Vendedor reg) {
    FILE* p = fopen(nombreArchivo, "ab");
    if (p == nullptr) return false;
    bool ok = fwrite(&reg, sizeof(Vendedor), 1, p);
    fclose(p);
    return ok;
}

bool ArchivoVendedor::guardar(Vendedor reg, int pos) {
    FILE* p = fopen(nombreArchivo, "rb+");
    if (p == nullptr) return false;
    fseek(p, pos * sizeof(Vendedor), SEEK_SET);
    bool ok = fwrite(&reg, sizeof(Vendedor), 1, p);
    fclose(p);
    return ok;
}

int ArchivoVendedor::buscarPorId(int id) {
    int cant = contarRegistros();
    for (int i = 0; i < cant; i++) {
        Vendedor reg = leer(i);
        if (reg.getEstado() == true && reg.getId() == id) {
            return i;
        }
    }
    return -1;
}

Vendedor ArchivoVendedor::leer(int pos) {
    Vendedor reg;
    FILE* p = fopen(nombreArchivo, "rb");
    if (p == nullptr) return reg;
    fseek(p, pos * sizeof(Vendedor), SEEK_SET);
    fread(&reg, sizeof(Vendedor), 1, p);
    fclose(p);
    return reg;
}

int ArchivoVendedor::contarRegistros() {
    FILE* p = fopen(nombreArchivo, "rb");
    if (p == nullptr) return 0;
    fseek(p, 0, SEEK_END);
    int bytes = ftell(p);
    fclose(p);
    return bytes / sizeof(Vendedor);
}

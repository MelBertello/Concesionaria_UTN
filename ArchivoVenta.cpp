#include "ArchivoVenta.h"
#include <cstdio>
#include <cstring>

ArchivoVenta::ArchivoVenta(const char* n) {
    strcpy(nombreArchivo, n);
}

bool ArchivoVenta::guardar(Venta reg) {
    FILE* p = fopen(nombreArchivo, "ab");
    if (p == nullptr) return false;
    bool ok = fwrite(&reg, sizeof(Venta), 1, p);
    fclose(p);
    return ok;
}

bool ArchivoVenta::guardar(Venta reg, int pos) {
    FILE* p = fopen(nombreArchivo, "rb+");
    if (p == nullptr) return false;
    fseek(p, pos * sizeof(Venta), SEEK_SET);
    bool ok = fwrite(&reg, sizeof(Venta), 1, p);
    fclose(p);
    return ok;
}

int ArchivoVenta::buscarPorId(int id) {
    int cant = contarRegistros();
    for (int i = 0; i < cant; i++) {
        Venta reg = leer(i);
        if (reg.getIdVenta() == id) {
            return i;
        }
    }
    return -1;
}

Venta ArchivoVenta::leer(int pos) {
    Venta reg;
    FILE* p = fopen(nombreArchivo, "rb");
    if (p == nullptr) return reg;
    fseek(p, pos * sizeof(Venta), SEEK_SET);
    fread(&reg, sizeof(Venta), 1, p);
    fclose(p);
    return reg;
}

int ArchivoVenta::contarRegistros() {
    FILE* p = fopen(nombreArchivo, "rb");
    if (p == nullptr) return 0;
    fseek(p, 0, SEEK_END);
    int bytes = ftell(p);
    fclose(p);
    return bytes / sizeof(Venta);
}

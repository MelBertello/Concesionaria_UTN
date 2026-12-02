#include "ArchivoVehiculo.h"
#include <cstdio>
#include <cstring>

ArchivoVehiculo::ArchivoVehiculo(const char* n){
strcpy(nombreArchivo, n);
}
bool ArchivoVehiculo::guardar(Vehiculo reg) {
    FILE* p = fopen(nombreArchivo, "ab");
    if (p == nullptr) return false;
    bool ok = fwrite(&reg, sizeof(Vehiculo), 1, p);
    fclose(p);
    return ok;
}

bool ArchivoVehiculo::guardar(Vehiculo reg, int pos) {
    FILE* p = fopen(nombreArchivo, "rb+");
    if (p == nullptr) return false;
    fseek(p, pos * sizeof(Vehiculo), SEEK_SET);
    bool ok = fwrite(&reg, sizeof(Vehiculo), 1, p);
    fclose(p);
    return ok;
}

int ArchivoVehiculo::buscarPorId(int id) {
    int cant = contarRegistros();
    for (int i = 0; i < cant; i++) {
        Vehiculo reg = leer(i);
        if (reg.getEstado() == true && reg.getIdVehiculo() == id) {
            return i;
        }
    }
    return -1;
}

int ArchivoVehiculo::buscarPorPatente(const char* patente) {
    int cant = contarRegistros();
    for (int i = 0; i < cant; i++) {
        Vehiculo reg = leer(i);
        if (reg.getEstado() == true && strcmp(reg.getPatente(), patente) == 0) {
            return i;
        }
    }
    return -1;
}

Vehiculo ArchivoVehiculo::leer(int pos) {
    Vehiculo reg;
    FILE* p = fopen(nombreArchivo, "rb");
    if (p == nullptr) return reg;
    fseek(p, pos * sizeof(Vehiculo), SEEK_SET);
    fread(&reg, sizeof(Vehiculo), 1, p);
    fclose(p);
    return reg;
}

int ArchivoVehiculo::contarRegistros() {
    FILE* p = fopen(nombreArchivo, "rb");
    if (p == nullptr) return 0;
    fseek(p, 0, SEEK_END);
    int bytes = ftell(p);
    fclose(p);
    return bytes / sizeof(Vehiculo);
}

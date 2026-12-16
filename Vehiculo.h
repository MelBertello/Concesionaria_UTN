#pragma once

class Vehiculo {
private:
    int idVehiculo;
    char patente[10];
    char marca[30];
    char modelo[30];
    int anio;
    char tipo[20];
    int estadoVehiculo; // 1: Nuevo, 2: Usado
    int kilometros;
    float precioVenta;
    bool disponible;
    bool estado;        // false: baja logica
public:
    Vehiculo();

    void setIdVehiculo(int id);
    void setPatente(const char* pat);
    void setMarca(const char* mar);
    void setModelo(const char* mod);
    void setAnio(int a);
    void setTipo(const char* t);
    void setEstadoVehiculo(int estVeh);
    void setKilometros(int km);
    void setPrecioVenta(float precio);
    void setDisponible(bool disp);
    void setEstado(bool est);

    int getIdVehiculo();
    const char* getPatente();
    const char* getMarca();
    const char* getModelo();
    int getAnio();
    const char* getTipo();
    int getEstadoVehiculo();
    int getKilometros();
    float getPrecioVenta();
    bool getDisponible();
    bool getEstado();

    void cargar(const char* pat = "");
    void mostrar();
};

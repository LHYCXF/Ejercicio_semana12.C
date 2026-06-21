#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>
#include <string.h>

#define MAX_VEHICULOS 100
#define MAX_CLIENTES  100
#define MAX_VENTAS    100
#define MAX_STR       50

#define FILE_VEHICULOS "vehiculos.dat"
#define FILE_CLIENTES  "clientes.dat"
#define FILE_VENTAS    "ventas.dat"

struct vehiculo {
    int   id;
    char  marca[MAX_STR];
    char  modelo[MAX_STR];
    char  tipo[MAX_STR];
    int   anio;
    float precio;
    int   esNuevo;      /* 1 = nuevo, 0 = usado */
    int   disponible;   /* 1 = disponible, 0 = vendido */
};

struct cliente {
    int  id;
    char nombre[MAX_STR];
    int  edad;
    char cedula[MAX_STR];
    char telefono[MAX_STR];
};

struct venta {
    int   idVenta;
    int   idCliente;
    int   idVehiculo;
    float precioFinal;
    char  fecha[MAX_STR];
};

int menu();
int menuVehiculos();
int menuClientes();
int menuVentas();


int  validarIntRango(int a, int b);
void leerCadena(char *cadena, int n);
int  validateInteger();


void cargarVehiculos(struct vehiculo lista[], int *n);
void guardarVehiculos(struct vehiculo lista[], int n);
void ingresarVehiculo(struct vehiculo lista[], int *n);
void mostrarVehiculos(struct vehiculo lista[], int n);
int  buscarVehiculoPorId(struct vehiculo lista[], int n, int id);
void buscarVehiculosPorFiltro(struct vehiculo lista[], int n,
                               char *tipo, char *marca, float precioMax);

void cargarClientes(struct cliente lista[], int *n);
void guardarClientes(struct cliente lista[], int n);
void ingresarCliente(struct cliente lista[], int *n);
void mostrarClientes(struct cliente lista[], int n);
int  buscarClientePorId(struct cliente lista[], int n, int id);
void cargarVentas(struct venta lista[], int *n);
void guardarVentas(struct venta lista[], int n);
void realizarVenta(struct vehiculo listaV[], int *nV,
                   struct cliente listaC[], int nC,
                   struct venta   listaVn[], int *nVn);
void mostrarVentas(struct venta lista[], int n,
                   struct vehiculo listaV[], int nV,
                   struct cliente listaC[], int nC);

#endif
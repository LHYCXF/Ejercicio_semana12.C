#include <stdio.h>
#include <string.h>
#include "funciones.h"

/* ============================================================
 *  UTILIDADES (funciones proporcionadas)
 * ============================================================ */
int validarIntRango(int a, int b)
{
    int n = 0, aux = 0;
    do
    {
        aux = scanf("%d", &n);
        while ((getchar()) != '\n');
        if (aux != 1 || n < a || n > b)
        {
            printf("Error: el valor ingresado es invalido\n");
            printf("vuelve a ingresarlo: ");
        }
    } while (aux != 1 || n < a || n > b);
    return n;
}

void leerCadena(char *cadena, int n)
{
    int len;
    fgets(cadena, n, stdin);
    len = strlen(cadena) - 1;
    cadena[len] = '\0';
}

int validateInteger()
{
    int number, result;
    do
    {
        result = scanf("%d", &number);
        if (result != 1)
        {
            printf("Error. Ingrese un numero entero: ");
            while (getchar() != '\n');
        }
    } while (result != 1);
    return number;
}

/* ============================================================
 *  MENÚS
 * ============================================================ */
int menu()
{

    printf("|  CONCESIONARIA \"RUEDAS DE ORO\"      \n");
    printf("|--------------------------------------|\n");
    printf("|  1.- Gestion de vehiculos            |\n");
    printf("|  2.- Gestion de clientes             |\n");
    printf("|  3.- Ventas                          |\n");
    printf("|  4.- Salir                           |\n");
    printf("|--------------------------------------|\n");
    printf(">> ");
    return validarIntRango(1, 4);
}

int menuVehiculos()
{
    printf("\n--- VEHICULOS ---\n");
    printf("1.- Registrar vehiculo\n");
    printf("2.- Mostrar vehiculos\n");
    printf("3.- Buscar vehiculo por filtro\n");
    printf("4.- Volver\n");
    printf(">> ");
    return validarIntRango(1, 4);
}

int menuClientes()
{
    printf("\n--- CLIENTES ---\n");
    printf("1.- Registrar cliente\n");
    printf("2.- Mostrar clientes\n");
    printf("3.- Volver\n");
    printf(">> ");
    return validarIntRango(1, 3);
}

int menuVentas()
{
    printf("\n--- VENTAS ---\n");
    printf("1.- Realizar venta\n");
    printf("2.- Ver historial de ventas\n");
    printf("3.- Volver\n");
    printf(">> ");
    return validarIntRango(1, 3);
}

/* ============================================================
 *  VEHÍCULOS - ARCHIVOS BINARIOS
 * ============================================================ */
void cargarVehiculos(struct vehiculo lista[], int *n)
{
    FILE *f = fopen(FILE_VEHICULOS, "rb");
    *n = 0;
    if (!f) return;
    while (fread(&lista[*n], sizeof(struct vehiculo), 1, f) == 1)
        (*n)++;
    fclose(f);
}

void guardarVehiculos(struct vehiculo lista[], int n)
{
    FILE *f = fopen(FILE_VEHICULOS, "wb");
    if (!f) { printf("Error al guardar vehiculos.\n"); return; }
    fwrite(lista, sizeof(struct vehiculo), n, f);
    fclose(f);
}

void ingresarVehiculo(struct vehiculo lista[], int *n)
{
    if (*n >= MAX_VEHICULOS)
    {
        printf("Error: inventario de vehiculos lleno.\n");
        return;
    }

    int espacio_libre = MAX_VEHICULOS - *n;
    printf("\nCantidad de vehiculos a registrar (Disponibles: %d): ", espacio_libre);
    int cantidad = validarIntRango(1, espacio_libre);

    int inicio = *n;
    int limite = inicio + cantidad;

    for (int i = inicio; i < limite; i++)
    {
        printf("\n--- Registro del vehiculo %d ---\n", i + 1);

        printf("ID (numero entero): ");
        lista[i].id = validarIntRango(1, 99999);

        printf("Marca: ");
        leerCadena(lista[i].marca, MAX_STR);

        printf("Modelo: ");
        leerCadena(lista[i].modelo, MAX_STR);

        printf("Tipo (Sedan/Camioneta/SUV/Hatchback): ");
        leerCadena(lista[i].tipo, MAX_STR);

        printf("Año: ");
        lista[i].anio = validarIntRango(1900, 2026);

        printf("Precio: $");
        while (scanf("%f", &lista[i].precio) != 1 || lista[i].precio <= 0)
        {
            printf("Precio invalido. Ingrese nuevamente: $");
            while (getchar() != '\n');
        }
        while (getchar() != '\n');

        printf("¿Es nuevo? (1=Si / 0=No): ");
        lista[i].esNuevo    = validarIntRango(0, 1);
        lista[i].disponible = 1;

        (*n)++;
    }

    guardarVehiculos(lista, *n);
    printf("\n¡Vehiculos registrados exitosamente!\n");
}

void mostrarVehiculos(struct vehiculo lista[], int n)
{
    if (n == 0)
    {
        printf("\nNo hay vehiculos registrados.\n");
        return;
    }
    printf("\n#\tID\t%-12s\t%-15s\t%-12s\tAnio\t%-10s\tEstado\t\tDisp.\n",
           "Marca", "Modelo", "Tipo", "Precio");
    printf("--------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++)
    {
        printf("%d\t%d\t%-12s\t%-15s\t%-12s\t%d\t$%-10.2f\t%-10s\t%s\n",
               i + 1,
               lista[i].id,
               lista[i].marca,
               lista[i].modelo,
               lista[i].tipo,
               lista[i].anio,
               lista[i].precio,
               lista[i].esNuevo    ? "Nuevo"      : "Usado",
               lista[i].disponible ? "Disponible" : "Vendido");
    }
    printf("\n");
}

int buscarVehiculoPorId(struct vehiculo lista[], int n, int id)
{
    for (int i = 0; i < n; i++)
        if (lista[i].id == id) return i;
    return -1;
}

void buscarVehiculosPorFiltro(struct vehiculo lista[], int n,
                               char *tipo, char *marca, float precioMax)
{
    int encontrado = 0;

    printf("\n#\tID\t%-12s\t%-15s\t%-12s\tAnio\t%-10s\tEstado\n",
           "Marca", "Modelo", "Tipo", "Precio");
    printf("------------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++)
    {
        if (!lista[i].disponible) continue;

        int coincideTipo  = (strlen(tipo)  == 0 || strcasecmp(lista[i].tipo,  tipo)  == 0);
        int coincideMarca = (strlen(marca) == 0 || strcasecmp(lista[i].marca, marca) == 0);
        int coincidePrecio = (precioMax <= 0 || lista[i].precio <= precioMax);

        if (coincideTipo && coincideMarca && coincidePrecio)
        {
            printf("%d\t%d\t%-12s\t%-15s\t%-12s\t%d\t$%-10.2f\t%s\n",
                   i + 1,
                   lista[i].id,
                   lista[i].marca,
                   lista[i].modelo,
                   lista[i].tipo,
                   lista[i].anio,
                   lista[i].precio,
                   lista[i].esNuevo ? "Nuevo" : "Usado");
            encontrado = 1;
        }
    }

    if (!encontrado)
        printf("No se encontraron vehiculos con esos criterios.\n");
    printf("\n");
}

/* ============================================================
 *  CLIENTES - ARCHIVOS BINARIOS
 * ============================================================ */
void cargarClientes(struct cliente lista[], int *n)
{
    FILE *f = fopen(FILE_CLIENTES, "rb");
    *n = 0;
    if (!f) return;
    while (fread(&lista[*n], sizeof(struct cliente), 1, f) == 1)
        (*n)++;
    fclose(f);
}

void guardarClientes(struct cliente lista[], int n)
{
    FILE *f = fopen(FILE_CLIENTES, "wb");
    if (!f) { printf("Error al guardar clientes.\n"); return; }
    fwrite(lista, sizeof(struct cliente), n, f);
    fclose(f);
}

void ingresarCliente(struct cliente lista[], int *n)
{
    if (*n >= MAX_CLIENTES)
    {
        printf("Error: lista de clientes llena.\n");
        return;
    }

    int espacio_libre = MAX_CLIENTES - *n;
    printf("\nCantidad de clientes a registrar (Disponibles: %d): ", espacio_libre);
    int cantidad = validarIntRango(1, espacio_libre);

    int inicio = *n;
    int limite = inicio + cantidad;

    for (int i = inicio; i < limite; i++)
    {
        printf("\n--- Registro del cliente %d ---\n", i + 1);

        printf("ID (numero entero): ");
        lista[i].id = validarIntRango(1, 99999);

        printf("Nombre: ");
        leerCadena(lista[i].nombre, MAX_STR);

        printf("Edad: ");
        lista[i].edad = validarIntRango(1, 120);

        printf("Cedula: ");
        leerCadena(lista[i].cedula, MAX_STR);

        printf("Telefono: ");
        leerCadena(lista[i].telefono, MAX_STR);

        (*n)++;
    }

    guardarClientes(lista, *n);
    printf("\n¡Clientes registrados exitosamente!\n");
}

void mostrarClientes(struct cliente lista[], int n)
{
    if (n == 0)
    {
        printf("\nNo hay clientes registrados.\n");
        return;
    }
    printf("\n#\tID\t%-20s\tEdad\t%-12s\t%-12s\n",
           "Nombre", "Cedula", "Telefono");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++)
    {
        printf("%d\t%d\t%-20s\t%d\t%-12s\t%-12s\n",
               i + 1,
               lista[i].id,
               lista[i].nombre,
               lista[i].edad,
               lista[i].cedula,
               lista[i].telefono);
    }
    printf("\n");
}

int buscarClientePorId(struct cliente lista[], int n, int id)
{
    for (int i = 0; i < n; i++)
        if (lista[i].id == id) return i;
    return -1;
}

/* ============================================================
 *  VENTAS - ARCHIVOS BINARIOS
 * ============================================================ */
void cargarVentas(struct venta lista[], int *n)
{
    FILE *f = fopen(FILE_VENTAS, "rb");
    *n = 0;
    if (!f) return;
    while (fread(&lista[*n], sizeof(struct venta), 1, f) == 1)
        (*n)++;
    fclose(f);
}

void guardarVentas(struct venta lista[], int n)
{
    FILE *f = fopen(FILE_VENTAS, "wb");
    if (!f) { printf("Error al guardar ventas.\n"); return; }
    fwrite(lista, sizeof(struct venta), n, f);
    fclose(f);
}

void realizarVenta(struct vehiculo listaV[], int *nV,
                   struct cliente listaC[], int nC,
                   struct venta   listaVn[], int *nVn)
{
    if (*nVn >= MAX_VENTAS)
    {
        printf("Error: historial de ventas lleno.\n");
        return;
    }

    printf("\n=== REALIZAR VENTA ===\n");

    /* Paso 1: seleccionar cliente */
    mostrarClientes(listaC, nC);
    printf("Ingrese el ID del cliente: ");
    int idCliente = validateInteger();
    int idxC = buscarClientePorId(listaC, nC, idCliente);
    if (idxC == -1)
    {
        printf("Cliente no encontrado.\n");
        return;
    }
    printf("Cliente: %s\n", listaC[idxC].nombre);

    /* Paso 2: filtrar vehiculos por preferencias */
    char tipo[MAX_STR]  = "";
    char marca[MAX_STR] = "";
    float presupuesto   = 0;

    printf("\n-- Preferencias del cliente --\n");
    printf("Tipo de vehiculo (dejar vacio para cualquiera): ");
    leerCadena(tipo, MAX_STR);

    printf("Marca preferida (dejar vacio para cualquiera): ");
    leerCadena(marca, MAX_STR);

    printf("Presupuesto maximo ($0 para sin limite): $");
    while (scanf("%f", &presupuesto) != 1 || presupuesto < 0)
    {
        printf("Valor invalido. Ingrese nuevamente: $");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    printf("\n-- Vehiculos disponibles --");
    buscarVehiculosPorFiltro(listaV, *nV, tipo, marca, presupuesto);

    /* Paso 3: seleccionar vehiculo */
    printf("Ingrese el ID del vehiculo (0 para cancelar): ");
    int idVehiculo = validateInteger();
    if (idVehiculo == 0) { printf("Venta cancelada.\n"); return; }

    int idxV = buscarVehiculoPorId(listaV, *nV, idVehiculo);
    if (idxV == -1)
    {
        printf("Vehiculo no encontrado.\n");
        return;
    }
    if (!listaV[idxV].disponible)
    {
        printf("El vehiculo ya fue vendido.\n");
        return;
    }

    /* Paso 4: confirmar */
    printf("\n--- Resumen de venta ---\n");
    printf("Cliente : %s\n", listaC[idxC].nombre);
    printf("Vehiculo: %s %s %d\n",
           listaV[idxV].marca, listaV[idxV].modelo, listaV[idxV].anio);
    printf("Precio  : $%.2f\n", listaV[idxV].precio);
    printf("¿Confirmar venta? (1=Si / 0=No): ");
    int confirmacion = validarIntRango(0, 1);
    if (confirmacion == 0) { printf("Venta cancelada.\n"); return; }

    /* Paso 5: registrar */
    int idx = *nVn;
    listaVn[idx].idVenta    = idx + 1;
    listaVn[idx].idCliente  = idCliente;
    listaVn[idx].idVehiculo = idVehiculo;
    listaVn[idx].precioFinal = listaV[idxV].precio;

    printf("Fecha de la venta (dd/mm/yyyy): ");
    leerCadena(listaVn[idx].fecha, MAX_STR);

    /* Marcar vehiculo como vendido */
    listaV[idxV].disponible = 0;

    (*nVn)++;
    guardarVentas(listaVn, *nVn);
    guardarVehiculos(listaV, *nV);

    printf("\n¡Venta registrada exitosamente! ID de venta: %d\n", listaVn[idx].idVenta);
}

void mostrarVentas(struct venta lista[], int n,
                   struct vehiculo listaV[], int nV,
                   struct cliente listaC[], int nC)
{
    if (n == 0)
    {
        printf("\nNo hay ventas registradas.\n");
        return;
    }
    printf("\n#\tID Venta\tCliente\t\t\tVehiculo\t\t\tPrecio\t\tFecha\n");
    printf("--------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++)
    {
        int idxC = buscarClientePorId(listaC, nC, lista[i].idCliente);
        int idxV = buscarVehiculoPorId(listaV, nV, lista[i].idVehiculo);

        char nombreCliente[MAX_STR]       = "Desconocido";
        char nombreVehiculo[MAX_STR * 2]  = "Desconocido";

        if (idxC != -1)
            snprintf(nombreCliente, MAX_STR, "%s", listaC[idxC].nombre);
        if (idxV != -1)
            snprintf(nombreVehiculo, MAX_STR * 2, "%s %s", listaV[idxV].marca, listaV[idxV].modelo);

        printf("%d\t%d\t\t%-20s\t%-20s\t$%-10.2f\t%s\n",
               i + 1,
               lista[i].idVenta,
               nombreCliente,
               nombreVehiculo,
               lista[i].precioFinal,
               lista[i].fecha);
    }
    printf("\n");
}
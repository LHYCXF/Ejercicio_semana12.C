#include <stdio.h>
#include <string.h>
#include "funciones.h"

int main()
{
    /* Arrays en memoria (se cargan desde archivo al inicio) */
    struct vehiculo listaVehiculos[MAX_VEHICULOS];
    struct cliente  listaClientes[MAX_CLIENTES];
    struct venta    listaVentas[MAX_VENTAS];

    int nVehiculos = 0;
    int nClientes  = 0;
    int nVentas    = 0;

    /* Cargar datos persistidos */
    cargarVehiculos(listaVehiculos, &nVehiculos);
    cargarClientes(listaClientes,   &nClientes);
    cargarVentas(listaVentas,       &nVentas);

    int opcion;
    int continuar = 1;

    do
    {
        opcion = menu();

        switch (opcion)
        {
            /* ── VEHÍCULOS ── */
            case 1:
            {
                int opc2;
                int continuar2 = 1;
                do
                {
                    opc2 = menuVehiculos();
                    switch (opc2)
                    {
                        case 1:
                            ingresarVehiculo(listaVehiculos, &nVehiculos);
                            break;

                        case 2:
                            mostrarVehiculos(listaVehiculos, nVehiculos);
                            break;

                        case 3:
                        {
                            char tipo[MAX_STR]  = "";
                            char marca[MAX_STR] = "";
                            float presupuesto   = 0;

                            printf("Tipo (dejar vacio para todos): ");
                            leerCadena(tipo, MAX_STR);

                            printf("Marca (dejar vacio para todas): ");
                            leerCadena(marca, MAX_STR);

                            printf("Precio maximo ($0 para sin limite): $");
                            while (scanf("%f", &presupuesto) != 1 || presupuesto < 0)
                            {
                                printf("Valor invalido. Ingrese nuevamente: $");
                                while (getchar() != '\n');
                            }
                            while (getchar() != '\n');

                            buscarVehiculosPorFiltro(listaVehiculos, nVehiculos,
                                                     tipo, marca, presupuesto);
                            break;
                        }

                        case 4:
                            continuar2 = 0;
                            break;
                    }
                } while (continuar2 == 1);
                break;
            }

            /* ── CLIENTES ── */
            case 2:
            {
                int opc2;
                int continuar2 = 1;
                do
                {
                    opc2 = menuClientes();
                    switch (opc2)
                    {
                        case 1:
                            ingresarCliente(listaClientes, &nClientes);
                            break;

                        case 2:
                            mostrarClientes(listaClientes, nClientes);
                            break;

                        case 3:
                            continuar2 = 0;
                            break;
                    }
                } while (continuar2 == 1);
                break;
            }

            /* ── VENTAS ── */
            case 3:
            {
                int opc2;
                int continuar2 = 1;
                do
                {
                    opc2 = menuVentas();
                    switch (opc2)
                    {
                        case 1:
                            realizarVenta(listaVehiculos, &nVehiculos,
                                          listaClientes,  nClientes,
                                          listaVentas,   &nVentas);
                            break;

                        case 2:
                            mostrarVentas(listaVentas, nVentas,
                                          listaVehiculos, nVehiculos,
                                          listaClientes,  nClientes);
                            break;

                        case 3:
                            continuar2 = 0;
                            break;
                    }
                } while (continuar2 == 1);
                break;
            }

            /* ── SALIR ── */
            case 4:
            {
                int salir = 0;
                printf("\n¿Quiere salir del sistema? (1=Si / 2=No): ");
                salir = validarIntRango(1, 2);
                if (salir == 1)
                {
                    printf("\nSaliendo del programa...\n\n");
                    continuar = 0;
                }
                break;
            }
        }

    } while (continuar == 1);

    return 0;
}
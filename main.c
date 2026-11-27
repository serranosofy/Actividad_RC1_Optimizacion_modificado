#include <stdio.h>
#include <stdlib.h>
#include "funciones.h"

int main(void) {
    /* Arreglos dinamicos: empiezan vacios y crecen segun se necesite */
    char (*nombres)[LONG_NOMBRE] = NULL;
    int *tipos = NULL;          /* 1 = Importacion, 2 = Exportacion */
    int *cantidades = NULL;
    float *valores = NULL;      /* Valor unitario en USD */
    float *pesos = NULL;        /* Peso unitario en kg */

    int totalArticulos = 0;
    int capacidad = 0;
    int opcion;

    printf("==================================================\n");
    printf("  Empresa de Soluciones Tecnologicas\n");
    printf("  Control de articulos importados y exportados\n");
    printf("==================================================\n");

    float presupuesto = leerFlotantePositivo("Presupuesto disponible para importaciones (USD > 0): ");
    float capacidadCarga = leerFlotantePositivo("Capacidad maxima de carga/bodega (kg > 0): ");

    do {
        printf("\nMenu Principal\n");
        printf("1. Registrar articulo\n");
        printf("2. Editar articulo\n");
        printf("3. Eliminar articulo\n");
        printf("4. Listar articulos\n");
        printf("5. Evaluar operaciones de comercio exterior\n");
        printf("6. Salir\n");
        opcion = leerEnteroRango("Opcion: ", 1, 6);

        switch (opcion) {
            case 1:
                ingresarArticulo(&nombres, &tipos, &cantidades, &valores, &pesos,
                                 &totalArticulos, &capacidad);
                break;
            case 2:
                editarArticulo(nombres, tipos, cantidades, valores, pesos, totalArticulos);
                break;
            case 3:
                eliminarArticulo(nombres, tipos, cantidades, valores, pesos, &totalArticulos);
                break;
            case 4:
                listarArticulos(nombres, tipos, cantidades, valores, pesos, totalArticulos);
                break;
            case 5:
                if (totalArticulos == 0) {
                    printf("\nNo hay articulos registrados para evaluar.\n");
                } else {
                    float totalImp = 0.0f, totalExp = 0.0f, pesoTotal = 0.0f;
                    int esFactible = 0;

                    evaluarOperaciones(tipos, cantidades, valores, pesos, totalArticulos,
                                       presupuesto, capacidadCarga,
                                       &totalImp, &totalExp, &pesoTotal, &esFactible);

                    printf("\nResultados:\n");
                    printf("Articulos registrados: %d (Importacion: %d, Exportacion: %d)\n",
                           totalArticulos,
                           contarPorTipo(tipos, totalArticulos, TIPO_IMPORTACION),
                           contarPorTipo(tipos, totalArticulos, TIPO_EXPORTACION));
                    printf("Costo total de importaciones: %.2f USD (Presupuesto: %.2f)\n",
                           totalImp, presupuesto);
                    printf("Valor total de exportaciones: %.2f USD\n", totalExp);
                    printf("Balanza comercial (exportaciones - importaciones): %.2f USD\n",
                           totalExp - totalImp);
                    printf("Peso total de la mercancia: %.2f kg (Capacidad: %.2f)\n",
                           pesoTotal, capacidadCarga);

                    if (esFactible) {
                        printf("Estado: La empresa puede realizar todas las operaciones.\n");
                    } else {
                        printf("Estado: No se pueden realizar todas las operaciones.\n");
                        if (totalImp > presupuesto) {
                            printf("Faltan %.2f USD de presupuesto para las importaciones.\n",
                                   totalImp - presupuesto);
                        }
                        if (pesoTotal > capacidadCarga) {
                            printf("Se excede la capacidad de carga en %.2f kg.\n",
                                   pesoTotal - capacidadCarga);
                        }
                    }
                }
                break;
            case 6:
                printf("\nSaliendo del programa...\n");
                break;
        }
    } while (opcion != 6);

    liberarMemoria(nombres, tipos, cantidades, valores, pesos);
    return 0;
}

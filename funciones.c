#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "funciones.h"

/* =====================================================
 *  Utilidades de entrada
 * ===================================================== */

void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

/* Si la entrada se termina (EOF), se cierra el programa para evitar ciclos infinitos */
static void verificarFinEntrada(int resultado) {
    if (resultado == EOF) {
        printf("\nFin de la entrada. Cerrando el programa.\n");
        exit(0);
    }
}

int leerEnteroRango(const char *mensaje, int min, int max) {
    int valor = 0;
    int ok;
    do {
        printf("%s", mensaje);
        ok = scanf("%d", &valor);
        verificarFinEntrada(ok);
        limpiarBuffer();
        if (ok != 1 || valor < min || valor > max) {
            printf("Valor invalido. Intente de nuevo.\n");
            ok = 0;
        }
    } while (!ok);
    return valor;
}

float leerFlotantePositivo(const char *mensaje) {
    float valor = 0.0f;
    int ok;
    do {
        printf("%s", mensaje);
        ok = scanf("%f", &valor);
        verificarFinEntrada(ok);
        limpiarBuffer();
        if (ok != 1 || valor <= 0.0f) {
            printf("Valor invalido. Debe ser un numero mayor que 0.\n");
            ok = 0;
        }
    } while (!ok);
    return valor;
}

/* Lee un nombre que puede contener espacios (ej: "Laptop Dell XPS") */
void leerNombre(const char *mensaje, char *destino) {
    int ok;
    do {
        printf("%s", mensaje);
        ok = scanf(" %49[^\n]", destino);   /* 49 = LONG_NOMBRE - 1 */
        verificarFinEntrada(ok);
        limpiarBuffer();
    } while (ok != 1);

    /* Quitar espacios al final */
    int fin = 0;
    while (*(destino + fin) != '\0') {
        fin++;
    }
    while (fin > 0 && *(destino + fin - 1) == ' ') {
        fin--;
        *(destino + fin) = '\0';
    }
}

/* =====================================================
 *  Utilidades de cadenas
 * ===================================================== */

int compararCadenasManual(const char *cad1, const char *cad2) {
    int i = 0;
    while (*(cad1 + i) != '\0' && *(cad2 + i) != '\0') {
        if (*(cad1 + i) != *(cad2 + i)) {
            return 0;
        }
        i++;
    }
    if (*(cad1 + i) == '\0' && *(cad2 + i) == '\0') {
        return 1;
    }
    return 0;
}

void copiarCadenaManual(char *destino, const char *origen) {
    int i = 0;
    while (*(origen + i) != '\0') {
        *(destino + i) = *(origen + i);
        i++;
    }
    *(destino + i) = '\0';
}

const char *textoTipo(int tipo) {
    if (tipo == TIPO_IMPORTACION) {
        return "Importacion";
    }
    return "Exportacion";
}

/* =====================================================
 *  Memoria dinamica: los arreglos crecen cuando se llenan,
 *  por eso no hay un limite fijo de articulos.
 * ===================================================== */

int ampliarCapacidad(char (**nombres)[LONG_NOMBRE], int **tipos, int **cantidades,
                     float **valores, float **pesos, int *capacidad) {
    if (*capacidad > INT_MAX / 2) {
        return 0;
    }
    int nueva = (*capacidad == 0) ? 4 : (*capacidad) * 2;

    /* Se usa un puntero temporal: si realloc falla, los datos anteriores no se pierden */
    char (*nNombres)[LONG_NOMBRE] = realloc(*nombres, (size_t)nueva * sizeof(**nombres));
    if (nNombres == NULL) return 0;
    *nombres = nNombres;

    int *nTipos = realloc(*tipos, (size_t)nueva * sizeof(int));
    if (nTipos == NULL) return 0;
    *tipos = nTipos;

    int *nCantidades = realloc(*cantidades, (size_t)nueva * sizeof(int));
    if (nCantidades == NULL) return 0;
    *cantidades = nCantidades;

    float *nValores = realloc(*valores, (size_t)nueva * sizeof(float));
    if (nValores == NULL) return 0;
    *valores = nValores;

    float *nPesos = realloc(*pesos, (size_t)nueva * sizeof(float));
    if (nPesos == NULL) return 0;
    *pesos = nPesos;

    *capacidad = nueva;
    return 1;
}

void liberarMemoria(char (*nombres)[LONG_NOMBRE], int *tipos, int *cantidades,
                    float *valores, float *pesos) {
    free(nombres);
    free(tipos);
    free(cantidades);
    free(valores);
    free(pesos);
}

/* =====================================================
 *  Gestion de articulos
 * ===================================================== */

int buscarArticulo(char (*nombres)[LONG_NOMBRE], int total, const char *objetivo) {
    for (int i = 0; i < total; i++) {
        if (compararCadenasManual(*(nombres + i), objetivo) == 1) {
            return i;
        }
    }
    return -1;
}

void ingresarArticulo(char (**nombres)[LONG_NOMBRE], int **tipos, int **cantidades,
                      float **valores, float **pesos, int *total, int *capacidad) {
    if (*total >= *capacidad) {
        if (!ampliarCapacidad(nombres, tipos, cantidades, valores, pesos, capacidad)) {
            printf("\nError: no hay memoria suficiente para registrar mas articulos.\n");
            return;
        }
    }

    int idx = *total;
    char nombreTmp[LONG_NOMBRE];

    printf("\nRegistro del articulo %d\n", idx + 1);
    leerNombre("Nombre o codigo del articulo: ", nombreTmp);

    if (buscarArticulo(*nombres, *total, nombreTmp) != -1) {
        printf("Ya existe un articulo con ese nombre. Use la opcion Editar.\n");
        return;
    }
    copiarCadenaManual(*(*nombres + idx), nombreTmp);

    *(*tipos + idx) = leerEnteroRango("Tipo de operacion (1 = Importacion, 2 = Exportacion): ",
                                      TIPO_IMPORTACION, TIPO_EXPORTACION);
    *(*cantidades + idx) = leerEnteroRango("Cantidad de unidades (> 0): ", 1, INT_MAX);
    *(*valores + idx) = leerFlotantePositivo("Valor unitario en USD (> 0): ");
    *(*pesos + idx) = leerFlotantePositivo("Peso unitario en kg (> 0): ");

    (*total)++;
    printf("Articulo registrado con exito. Total de articulos: %d\n", *total);
}

void editarArticulo(char (*nombres)[LONG_NOMBRE], int *tipos, int *cantidades,
                    float *valores, float *pesos, int total) {
    if (total == 0) {
        printf("\nNo hay articulos registrados.\n");
        return;
    }

    char buscado[LONG_NOMBRE];
    leerNombre("\nIngrese el nombre o codigo del articulo a editar: ", buscado);

    int idx = buscarArticulo(nombres, total, buscado);
    if (idx == -1) {
        printf("Articulo no encontrado.\n");
        return;
    }

    printf("\nEditando: %s (%s)\n", *(nombres + idx), textoTipo(*(tipos + idx)));

    char nombreTmp[LONG_NOMBRE];
    leerNombre("Nuevo nombre o codigo: ", nombreTmp);
    int otro = buscarArticulo(nombres, total, nombreTmp);
    if (otro != -1 && otro != idx) {
        printf("Ya existe otro articulo con ese nombre. Se conserva el nombre anterior.\n");
    } else {
        copiarCadenaManual(*(nombres + idx), nombreTmp);
    }

    *(tipos + idx) = leerEnteroRango("Nuevo tipo de operacion (1 = Importacion, 2 = Exportacion): ",
                                     TIPO_IMPORTACION, TIPO_EXPORTACION);
    *(cantidades + idx) = leerEnteroRango("Nueva cantidad de unidades (> 0): ", 1, INT_MAX);
    *(valores + idx) = leerFlotantePositivo("Nuevo valor unitario en USD (> 0): ");
    *(pesos + idx) = leerFlotantePositivo("Nuevo peso unitario en kg (> 0): ");

    printf("Articulo actualizado correctamente.\n");
}

void eliminarArticulo(char (*nombres)[LONG_NOMBRE], int *tipos, int *cantidades,
                      float *valores, float *pesos, int *total) {
    if (*total == 0) {
        printf("\nNo hay articulos registrados.\n");
        return;
    }

    char buscado[LONG_NOMBRE];
    leerNombre("\nIngrese el nombre o codigo del articulo a eliminar: ", buscado);

    int idx = buscarArticulo(nombres, *total, buscado);
    if (idx == -1) {
        printf("Articulo no encontrado.\n");
        return;
    }

    /* Se recorren hacia la izquierda los articulos siguientes */
    for (int i = idx; i < (*total - 1); i++) {
        copiarCadenaManual(*(nombres + i), *(nombres + (i + 1)));
        *(tipos + i) = *(tipos + (i + 1));
        *(cantidades + i) = *(cantidades + (i + 1));
        *(valores + i) = *(valores + (i + 1));
        *(pesos + i) = *(pesos + (i + 1));
    }

    (*total)--;
    printf("Articulo eliminado correctamente.\n");
}

void listarArticulos(char (*nombres)[LONG_NOMBRE], int *tipos, int *cantidades,
                     float *valores, float *pesos, int total) {
    if (total == 0) {
        printf("\nNo hay articulos registrados.\n");
        return;
    }

    printf("\nLista de articulos (%d):\n", total);
    printf("%-4s %-25s %-12s %10s %14s %12s\n",
           "No.", "Articulo", "Operacion", "Cantidad", "Valor U.(USD)", "Peso U.(kg)");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-4d %-25s %-12s %10d %14.2f %12.2f\n",
               i + 1, *(nombres + i), textoTipo(*(tipos + i)),
               *(cantidades + i), *(valores + i), *(pesos + i));
    }
}

/* =====================================================
 *  Evaluacion de las operaciones de comercio exterior
 * ===================================================== */

int contarPorTipo(int *tipos, int total, int tipo) {
    int contador = 0;
    for (int i = 0; i < total; i++) {
        if (*(tipos + i) == tipo) {
            contador++;
        }
    }
    return contador;
}

void evaluarOperaciones(int *tipos, int *cantidades, float *valores, float *pesos, int total,
                        float presupuesto, float capacidadCarga,
                        float *totalImportaciones, float *totalExportaciones,
                        float *pesoTotal, int *factible) {
    *totalImportaciones = 0.0f;
    *totalExportaciones = 0.0f;
    *pesoTotal = 0.0f;

    for (int i = 0; i < total; i++) {
        float subtotal = (*(cantidades + i)) * (*(valores + i));

        if (*(tipos + i) == TIPO_IMPORTACION) {
            *totalImportaciones += subtotal;
        } else {
            *totalExportaciones += subtotal;
        }
        *pesoTotal += (*(cantidades + i)) * (*(pesos + i));
    }

    /* Es factible si las importaciones caben en el presupuesto
       y toda la mercancia cabe en la capacidad de carga */
    if (*totalImportaciones <= presupuesto && *pesoTotal <= capacidadCarga) {
        *factible = 1;
    } else {
        *factible = 0;
    }
}

#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>

#define LONG_NOMBRE 50          /* Longitud maxima del nombre/codigo (49 + '\0') */
#define TIPO_IMPORTACION 1
#define TIPO_EXPORTACION 2

/* ---------- Utilidades de entrada ---------- */
void limpiarBuffer(void);
int leerEnteroRango(const char *mensaje, int min, int max);
float leerFlotantePositivo(const char *mensaje);
void leerNombre(const char *mensaje, char *destino);

/* ---------- Utilidades de cadenas ---------- */
int compararCadenasManual(const char *cad1, const char *cad2);
void copiarCadenaManual(char *destino, const char *origen);
const char *textoTipo(int tipo);

/* ---------- Memoria dinamica (sin limite de articulos) ---------- */
int ampliarCapacidad(char (**nombres)[LONG_NOMBRE], int **tipos, int **cantidades,
                     float **valores, float **pesos, int *capacidad);
void liberarMemoria(char (*nombres)[LONG_NOMBRE], int *tipos, int *cantidades,
                    float *valores, float *pesos);

/* ---------- Gestion de articulos ---------- */
int buscarArticulo(char (*nombres)[LONG_NOMBRE], int total, const char *objetivo);
void ingresarArticulo(char (**nombres)[LONG_NOMBRE], int **tipos, int **cantidades,
                      float **valores, float **pesos, int *total, int *capacidad);
void editarArticulo(char (*nombres)[LONG_NOMBRE], int *tipos, int *cantidades,
                    float *valores, float *pesos, int total);
void eliminarArticulo(char (*nombres)[LONG_NOMBRE], int *tipos, int *cantidades,
                      float *valores, float *pesos, int *total);
void listarArticulos(char (*nombres)[LONG_NOMBRE], int *tipos, int *cantidades,
                     float *valores, float *pesos, int total);

/* ---------- Evaluacion ---------- */
int contarPorTipo(int *tipos, int total, int tipo);
void evaluarOperaciones(int *tipos, int *cantidades, float *valores, float *pesos, int total,
                        float presupuesto, float capacidadCarga,
                        float *totalImportaciones, float *totalExportaciones,
                        float *pesoTotal, int *factible);

#endif

/* ===========================================================================
 * cronica.c  -  TU TRABAJO del Lab 11: la cronica en un archivo.
 * ---------------------------------------------------------------------------
 * Orden recomendado: cronica_escribir -> cronica_contar.
 * ========================================================================= */

#include "cronica.h"

#include <stdio.h>

int cronica_escribir(const char *ruta, const char *evento)
{
    /* TODO (Lab 11):
     *
     * 1. Abre el archivo en modo "a" (append: agrega al final; con "w"
     *    borrarias todo lo anterior):   FILE *f = fopen(ruta, "a");
     * 2. Si f es NULL (la carpeta no existe, no hay permiso...), return 0.
     * 3. Escribe el evento y un salto de linea:  fprintf(f, "%s\n", evento);
     * 4. fclose(f) y return 1.
     */
    FILE *f = fopen(ruta, "a");
    if (f == NULL) {
        return 0;
    }
    fprintf(f, "%s\n", evento);
    fclose(f);
    return 1;
}

int cronica_contar(const char *ruta)
{
    /* TODO (Lab 11):
     *
     * 1. Abre en modo "r" (leer). Si es NULL, el archivo no existe: return -1.
     * 2. Lee linea por linea hasta que fgets devuelva NULL, y cuentalas:
     *        char linea[CRONICA_LARGO];
     *        while (fgets(linea, sizeof(linea), f) != NULL) { ... }
     * 3. fclose(f) y devuelve la cuenta.
     */
    FILE *f = fopen(ruta, "r");
    if (f == NULL) {
        return -1;
    }
    char linea[CRONICA_LARGO];
    int cuenta = 0;
    while (fgets(linea, sizeof(linea), f) != NULL) {
        cuenta++;
    }
    fclose(f);
    return cuenta;
}

void cronica_mostrar(const char *ruta, int n)
{
    int total = cronica_contar(ruta);
    if (total <= 0) {
        printf("  (la cronica esta vacia)\n");
        return;
    }

    FILE *f = fopen(ruta, "r");
    if (f == NULL) {
        return;
    }
    char linea[CRONICA_LARGO];
    int i = 0;
    while (fgets(linea, sizeof(linea), f) != NULL) {
        if (i >= total - n) {
            printf("  - %s", linea);
        }
        i++;
    }
    fclose(f);
}

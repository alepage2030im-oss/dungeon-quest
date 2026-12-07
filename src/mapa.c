/* ===========================================================================
 * mapa.c  -  TU TRABAJO del Lab 10: el mapa y la tabla de dano.
 * ---------------------------------------------------------------------------
 * Orden recomendado: mapa_celda -> mapa_contar -> matriz_multiplicar.
 * Despues de cada una: probar.bat  (o make test).
 * ========================================================================= */

#include "mapa.h"

#include <stdio.h>

/* El nivel 1. Cada linea tiene exactamente MAPA_COLS caracteres. */
static const char *NIVEL_1[MAPA_FILAS] = {
    "############",
    "#@...#....T#",
    "#.##.#.##..#",
    "#..E...#E..#",
    "##.###.#.###",
    "#....#...E.#",
    "#.T#...#...#",
    "############",
};

void mapa_cargar(char mapa[MAPA_FILAS][MAPA_COLS])
{
    for (int i = 0; i < MAPA_FILAS; i++) {
        for (int j = 0; j < MAPA_COLS; j++) {
            mapa[i][j] = NIVEL_1[i][j];
        }
    }
}

void mapa_imprimir(char mapa[MAPA_FILAS][MAPA_COLS])
{
    for (int i = 0; i < MAPA_FILAS; i++) {
        printf("  ");
        for (int j = 0; j < MAPA_COLS; j++) {
            printf("%c", mapa[i][j]);
        }
        printf("\n");
    }
}

void mapa_imprimir_memoria(char mapa[MAPA_FILAS][MAPA_COLS])
{
    /* Las casillas del final de la fila 0 y del principio de la fila 1 */
    int casillas[][2] = { {0, 0}, {0, 1}, {0, 10}, {0, 11}, {1, 0}, {1, 1} };
    int n = (int) (sizeof(casillas) / sizeof(casillas[0]));

    printf("  casilla      direccion          bytes desde mapa[0][0]\n");
    for (int k = 0; k < n; k++) {
        int i = casillas[k][0];
        int j = casillas[k][1];
        char *p = &mapa[i][j];
        printf("  mapa[%d][%2d]  %p  %3ld\n", i, j, (void *) p, (long) (p - &mapa[0][0]));
    }
    printf("  (un char ocupa %zu byte; una fila entera, %zu bytes)\n",
           sizeof(char), sizeof(mapa[0]));
}

char mapa_celda(char mapa[MAPA_FILAS][MAPA_COLS], int fila, int col)
{
    /* TODO (Lab 10):
     *
     * 1. Si la casilla esta fuera del mapa, return '\0' SIN leerla:
     *        fila < 0, fila >= MAPA_FILAS, col < 0 o col >= MAPA_COLS
     *
     * 2. Si esta dentro, devuelvela usando SOLO punteros (sin corchetes):
     *        mapa + fila           apunta a la fila 'fila'
     *        *(mapa + fila)        es esa fila
     *        *(mapa + fila) + col  apunta a la casilla 'col' de esa fila
     *    y el * de afuera lee lo que hay ahi.
     */
    if (fila < 0 || fila >= MAPA_FILAS || col < 0 || col >= MAPA_COLS) {
        return '\0';
    }
    return *(*(mapa + fila) + col);
}

int mapa_contar(char mapa[MAPA_FILAS][MAPA_COLS], char simbolo)
{
    /* TODO (Lab 10): dos for anidados (filas y columnas). Por cada casilla,
     * si mapa_celda(mapa, i, j) == simbolo, suma 1. Devuelve la cuenta. */
    int cuenta = 0;
    for (int i = 0; i < MAPA_FILAS; i++) {
        for (int j = 0; j < MAPA_COLS; j++) {
            /* Se usa mapa_celda (como pide el enunciado) y no mapa[i][j]. */
            if (mapa_celda(mapa, i, j) == simbolo) {
                cuenta++;
            }
        }
    }
    return cuenta;
}

void matriz_imprimir(int M[][MAT_MAX], int filas, int cols)
{
    for (int i = 0; i < filas; i++) {
        printf("  [");
        for (int j = 0; j < cols; j++) {
            printf(" %4d", M[i][j]);
        }
        printf(" ]\n");
    }
}

int matriz_multiplicar(int A[][MAT_MAX], int filas_a, int cols_a,
                       int B[][MAT_MAX], int filas_b, int cols_b,
                       int C[][MAT_MAX])
{
    /* TODO (Lab 10):
     *
     * 1. La PRECONDICION, antes de tocar nada:
     *      - si cols_a != filas_b, return 0
     *      - si filas_a, cols_a o cols_b estan fuera de 1..MAT_MAX, return 0
     *    Si no se puede, se CANCELA de verdad: no se escribe nada en C.
     *
     * 2. Tres for anidados:
     *        for i en 0..filas_a-1          (cada heroe)
     *          for j en 0..cols_b-1         (cada enemigo)
     *            C[i][j] = 0;               <- C puede traer basura
     *            for k en 0..cols_a-1       (cada atributo)
     *              C[i][j] += A[i][k] * B[k][j];
     *
     * 3. return 1.
     */
    if (cols_a != filas_b) {
        return 0;
    }
    if (filas_a < 1 || filas_a > MAT_MAX ||
        cols_a  < 1 || cols_a  > MAT_MAX ||
        filas_b < 1 || filas_b > MAT_MAX ||
        cols_b  < 1 || cols_b  > MAT_MAX) {
        return 0;
    }

    for (int i = 0; i < filas_a; i++) {
        for (int j = 0; j < cols_b; j++) {
            /* C puede traer basura: hay que empezar la suma desde cero. */
            C[i][j] = 0;
            for (int k = 0; k < cols_a; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    return 1;
}

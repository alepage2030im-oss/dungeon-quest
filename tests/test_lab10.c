/* ===========================================================================
 * test_lab10.c  -  Pruebas del Lab 10: el mapa y la tabla de dano.
 *                  NO LO MODIFIQUES: es tu meta y es lo que se corrige.
 * ========================================================================= */

#include "prueba.h"
#include "mapa.h"

/* Llena la esquina filas x cols de M con los valores de una tabla. */
static void cargar(int M[][MAT_MAX], int filas, int cols, const int *valores)
{
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            M[i][j] = valores[i * cols + j];
        }
    }
}

/* Llena TODA la matriz con un mismo valor (para detectar basura). */
static void rellenar(int M[][MAT_MAX], int valor)
{
    for (int i = 0; i < MAT_MAX; i++) {
        for (int j = 0; j < MAT_MAX; j++) {
            M[i][j] = valor;
        }
    }
}

/* 1 si la esquina filas x cols de M es igual a la tabla esperada. */
static int igual(int M[][MAT_MAX], int filas, int cols, const int *esperado)
{
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            if (M[i][j] != esperado[i * cols + j]) {
                return 0;
            }
        }
    }
    return 1;
}

int main(void)
{
    printf("\n  ===== Lab 10: el mapa =====\n\n");

    char mapa[MAPA_FILAS][MAPA_COLS];
    mapa_cargar(mapa);

    VERIFICAR(mapa_celda(mapa, 0, 0) == '#', "mapa_celda(0, 0) es un muro");
    VERIFICAR(mapa_celda(mapa, 1, 1) == '@', "mapa_celda(1, 1) es el heroe");
    VERIFICAR(mapa_celda(mapa, 3, 8) == 'E', "mapa_celda(3, 8) es un enemigo");
    VERIFICAR(mapa_celda(mapa, 1, 10) == 'T', "mapa_celda(1, 10): la ultima casilla util de la fila 1");

    int todas = 1;
    for (int i = 0; i < MAPA_FILAS; i++) {
        for (int j = 0; j < MAPA_COLS; j++) {
            if (mapa_celda(mapa, i, j) != mapa[i][j]) {
                todas = 0;
            }
        }
    }
    VERIFICAR(todas, "mapa_celda coincide con mapa[i][j] en las 96 casillas");

    VERIFICAR(mapa_celda(mapa, -1, 0) == '\0' && mapa_celda(mapa, 0, -1) == '\0',
              "fuera del mapa (fila o columna -1): devuelve '\\0'");
    VERIFICAR(mapa_celda(mapa, MAPA_FILAS, 0) == '\0' && mapa_celda(mapa, 0, MAPA_COLS) == '\0',
              "fuera del mapa (fila 8 o columna 12): devuelve '\\0'");

    VERIFICAR(mapa_contar(mapa, 'E') == 3, "en el nivel 1 hay 3 enemigos");
    VERIFICAR(mapa_contar(mapa, 'T') == 2, "en el nivel 1 hay 2 tesoros");
    VERIFICAR(mapa_contar(mapa, 'Z') == 0, "un simbolo que no esta: 0");

    mapa[6][10] = 'E';
    VERIFICAR(mapa_contar(mapa, 'E') == 4, "se agrega un enemigo: ahora cuenta 4");

    printf("\n  ===== Lab 10: la tabla de dano =====\n\n");

    int A[MAT_MAX][MAT_MAX], B[MAT_MAX][MAT_MAX], C[MAT_MAX][MAT_MAX];

    /* Caso A: 3x3 por 3x3 */
    const int a1[] = { 1, -2,  3,   4,  5, -6,   7, -8,  9 };
    const int b1[] = { 7,  8,  9,  -1,  2,  3,   4, -5,  6 };
    const int c1[] = { 21, -11, 21,  -1, 72, 15,  93, -5, 93 };
    cargar(A, 3, 3, a1);
    cargar(B, 3, 3, b1);
    rellenar(C, 0);
    VERIFICAR(matriz_multiplicar(A, 3, 3, B, 3, 3, C) == 1, "caso A (3x3 por 3x3): devuelve 1");
    VERIFICAR(igual(C, 3, 3, c1), "caso A: C = [[21,-11,21],[-1,72,15],[93,-5,93]]");

    /* Caso B: 2x3 por 3x4 da 2x4 */
    const int a2[] = { 1, 2, 3,   4, 5, 6 };
    const int b2[] = { 1, 0, 0, 1,   0, 1, 0, 2,   0, 0, 1, 3 };
    const int c2[] = { 1, 2, 3, 14,   4, 5, 6, 32 };
    cargar(A, 2, 3, a2);
    cargar(B, 3, 4, b2);
    rellenar(C, 0);
    VERIFICAR(matriz_multiplicar(A, 2, 3, B, 3, 4, C) == 1 && igual(C, 2, 4, c2),
              "caso B (2x3 por 3x4): C es 2x4 = [[1,2,3,14],[4,5,6,32]]");

    /* Caso C: no se puede. C no se toca. */
    rellenar(C, 777);
    VERIFICAR(matriz_multiplicar(A, 3, 3, B, 2, 3, C) == 0, "caso C (3x3 por 2x3): devuelve 0");
    VERIFICAR(C[0][0] == 777 && C[2][2] == 777, "caso C: si no se puede, C queda intacta");

    /* Caso D: A x I = A */
    const int a4[] = { 2, 7, 1,   3, 5, 8,   6, 4, 9 };
    const int id[] = { 1, 0, 0,   0, 1, 0,   0, 0, 1 };
    cargar(A, 3, 3, a4);
    cargar(B, 3, 3, id);
    VERIFICAR(matriz_multiplicar(A, 3, 3, B, 3, 3, C) == 1 && igual(C, 3, 3, a4),
              "caso D: A por la identidad es A");

    /* La cuenta a mano, con C llena de basura */
    const int am[] = { 3, 1,   2, 4 };
    const int bm[] = { 2, 0,   5, 3 };
    const int cm[] = { 11, 3,   24, 12 };
    cargar(A, 2, 2, am);
    cargar(B, 2, 2, bm);
    rellenar(C, 999);
    VERIFICAR(matriz_multiplicar(A, 2, 2, B, 2, 2, C) == 1 && igual(C, 2, 2, cm),
              "con C llena de basura: [[11,3],[24,12]] (pone C en cero antes de sumar)");

    /* Dimensiones imposibles */
    rellenar(C, 777);
    VERIFICAR(matriz_multiplicar(A, 0, 0, B, 0, 0, C) == 0, "dimensiones 0: devuelve 0");
    VERIFICAR(matriz_multiplicar(A, 11, 2, B, 2, 2, C) == 0, "11 filas (mas que MAT_MAX): devuelve 0");
    VERIFICAR(C[0][0] == 777, "con dimensiones imposibles, C queda intacta");

    /* 1x1: el caso mas pequeno */
    A[0][0] = 6;
    B[0][0] = 7;
    VERIFICAR(matriz_multiplicar(A, 1, 1, B, 1, 1, C) == 1 && C[0][0] == 42, "1x1: 6 por 7 = 42");

    return RESUMEN("Lab 10");
}

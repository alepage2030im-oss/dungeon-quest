/* ===========================================================================
 * cronica.h  -  La cronica del juego: lo que pasa queda en un archivo. [Lab 11]
 * ---------------------------------------------------------------------------
 * Hasta ahora todo vivia en memoria y moria al cerrar el programa. Desde hoy,
 * cada opcion del menu anota una linea en datos/cronica.txt:
 *
 *     Abriste la mochila
 *     Exploraste el dungeon
 *     Dibujaste el bosque
 *
 * El archivo CRECE: cada vez que juegas se agregan lineas al final. En el
 * Lab 13 lo vas a comprimir con Huffman.
 *
 * Regla de oro de los archivos: un fclose por cada fopen, y fopen puede
 * fallar (devuelve NULL): siempre se revisa.
 *
 * Las firmas son EXACTAS: no las cambies, las pruebas las usan asi.
 * ========================================================================= */
#ifndef CRONICA_H
#define CRONICA_H

#define CRONICA_RUTA  "datos/cronica.txt"
#define CRONICA_LARGO 128              /* el largo maximo de una linea */

/* Agrega el evento como una linea nueva AL FINAL del archivo (modo "a").
 * Devuelve 1 si lo escribio, 0 si no pudo abrir el archivo. */
int cronica_escribir(const char *ruta, const char *evento);

/* Cuantas lineas tiene el archivo. Devuelve -1 si no existe. */
int cronica_contar(const char *ruta);

/* DADA. Muestra las ultimas 'n' lineas del archivo. */
void cronica_mostrar(const char *ruta, int n);

#endif /* CRONICA_H */

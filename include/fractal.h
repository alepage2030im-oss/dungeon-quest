/* ===========================================================================
 * fractal.h  -  El Bosque Fractal: un arbol que se dibuja a si mismo. [Lab 11]
 * ---------------------------------------------------------------------------
 * Una rama es una linea, y en su punta nacen DOS ramas mas cortas, que son
 * a su vez ramas... hasta que la profundidad llega a 0 (el CASO BASE).
 *
 *              \ /   \ /          profundidad 1: 4 ramitas
 *               \     /           profundidad 2: 2 ramas
 *                \   /
 *                  |              profundidad 3: el tronco
 *
 * El dibujo se guarda en un archivo SVG: un texto con una linea <line ...>
 * por cada rama. Se abre con el navegador, y GitHub lo muestra en el README.
 *
 * Coordenadas del SVG: (0, 0) es la esquina de ARRIBA a la izquierda, y la
 * y crece hacia ABAJO. Por eso, para subir, se RESTA en y.
 *
 * Las firmas son EXACTAS: no las cambies, las pruebas las usan asi.
 * ========================================================================= */
#ifndef FRACTAL_H
#define FRACTAL_H

#include <stdio.h>

#define FRACTAL_ANCHO 600
#define FRACTAL_ALTO  600
#define FRACTAL_RUTA  "datos/bosque.svg"

/* La forma del arbol. */
typedef struct {
    int    profundidad;   /* niveles de ramas; con 0 no se dibuja nada  */
    double largo;         /* largo del tronco, en pixeles               */
    double factor;        /* cada hija mide factor * su madre (0.7)     */
    double angulo;        /* cada hija gira +angulo y -angulo (25 grados) */
} Arbol;

/* DADA. Escribe UNA rama en el SVG: una linea de (x1, y1) a (x2, y2). Las
 * ramas con mas profundidad (las de abajo) salen mas gruesas y marrones. */
void fractal_linea(FILE *svg, double x1, double y1, double x2, double y2, int profundidad);

/* Dibuja una rama que sale de (x, y) hacia 'direccion' (en grados: 90 es
 * hacia arriba) y, en su punta, las dos hijas. Devuelve CUANTAS lineas
 * dibujo en total (ella y todas sus descendientes). Con profundidad 0 no
 * dibuja nada y devuelve 0. */
int fractal_rama(FILE *svg, double x, double y, double direccion,
                 double largo, int profundidad, const Arbol *a);

/* DADA. Abre el archivo, escribe la cabecera del SVG, dibuja el arbol desde
 * abajo al centro, escribe el cierre y cierra el archivo. Devuelve las
 * lineas dibujadas, o -1 si no pudo abrir el archivo. */
int fractal_svg(const char *ruta, Arbol a);

/* ------------------------------------------------- BONO (+2): el Jardinero
 * Una PILA con las ultimas JARDIN_MAX versiones del arbol, para deshacer.
 * Si esta llena y se guarda otra, se olvida la mas VIEJA (la de abajo).   */
#define JARDIN_MAX 5

typedef struct {
    Arbol versiones[JARDIN_MAX];   /* [0] la mas vieja ... [cantidad-1] el tope */
    int   cantidad;
} Jardin;

/* DADA. Deja la pila vacia. */
void jardin_iniciar(Jardin *j);

/* BONO. Apila una version. Si ya hay JARDIN_MAX, primero corre todas una
 * posicion hacia abajo (se pierde versiones[0]). Devuelve 1. */
int jardin_guardar(Jardin *j, Arbol a);

/* BONO. Desapila la version del tope y la copia en *destino. Devuelve 1, o
 * 0 si la pila estaba vacia (y entonces no toca *destino). */
int jardin_deshacer(Jardin *j, Arbol *destino);

#endif /* FRACTAL_H */

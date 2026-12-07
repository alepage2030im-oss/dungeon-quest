/* ===========================================================================
 * fractal.c  -  TU TRABAJO del Lab 11: el arbol recursivo.
 * ---------------------------------------------------------------------------
 * Orden recomendado: fractal_rama (primero SOLO el caso base y el tronco,
 * despues las dos hijas). Despues de cada paso: probar.bat  (o make test).
 * ========================================================================= */

#include "fractal.h"

#include <math.h>      /* sin, cos  (al compilar: -lm, el Makefile ya lo pone) */

#ifndef M_PI
#define M_PI 3.14159265358979323846   /* -std=c99 no lo define */
#endif

void fractal_linea(FILE *svg, double x1, double y1, double x2, double y2, int profundidad)
{
    const char *color = profundidad > 2 ? "#8b5a2b" : "#3a9d23";   /* tronco / hojas */
    double grosor = 1.0 + profundidad * 1.2;
    fprintf(svg, "  <line x1=\"%.2f\" y1=\"%.2f\" x2=\"%.2f\" y2=\"%.2f\" "
                 "stroke=\"%s\" stroke-width=\"%.1f\" stroke-linecap=\"round\"/>\n",
            x1, y1, x2, y2, color, grosor);
}

int fractal_rama(FILE *svg, double x, double y, double direccion,
                 double largo, int profundidad, const Arbol *a)
{
    /* TODO (Lab 11): ve por partes, con probar.bat despues de cada una.
     *
     * 1. CASO BASE, lo primero de todo:  si profundidad <= 0, return 0.
     *    Sin esto la funcion se llama a si misma para siempre y el
     *    programa se cae (stack overflow).
     *
     * 2. EL TRONCO. Calcula la punta de la rama:
     *        double rad = direccion * M_PI / 180.0;    (sin y cos usan radianes)
     *        double x2 = x + largo * cos(rad);
     *        double y2 = y - largo * sin(rad);         (en SVG, subir es RESTAR)
     *    y dibujala:   fractal_linea(svg, x, y, x2, y2, profundidad);
     *    -> con esto pasan las pruebas de profundidad 1.
     *
     * 3. LAS DOS HIJAS. Salen de la punta (x2, y2), miden largo * a->factor,
     *    una gira +a->angulo y la otra -a->angulo, y tienen profundidad - 1.
     *    Son dos llamadas a fractal_rama: la funcion se llama a si misma.
     *
     * 4. Devuelve 1 (tu rama) + lo que devolvio cada hija.
     */
    if (profundidad <= 0) {
    return 0;
    }

    double rad = direccion * M_PI / 180.0;
    double x2 = x + largo * cos(rad);
    double y2 = y - largo * sin(rad);
    fractal_linea(svg, x, y, x2, y2, profundidad);

    int lineas = 1;   /* mi propia rama */
    lineas += fractal_rama(svg, x2, y2, direccion + a->angulo,
                           largo * a->factor, profundidad - 1, a);
    lineas += fractal_rama(svg, x2, y2, direccion - a->angulo,
                           largo * a->factor, profundidad - 1, a);
    
    return lineas;
}

int fractal_svg(const char *ruta, Arbol a)
{
    FILE *svg = fopen(ruta, "w");
    if (svg == NULL) {
        return -1;
    }

    fprintf(svg, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%d\" height=\"%d\" "
                 "viewBox=\"0 0 %d %d\">\n", FRACTAL_ANCHO, FRACTAL_ALTO, FRACTAL_ANCHO, FRACTAL_ALTO);
    fprintf(svg, "  <rect width=\"100%%\" height=\"100%%\" fill=\"#f6f1e7\"/>\n");

    int lineas = fractal_rama(svg, FRACTAL_ANCHO / 2.0, FRACTAL_ALTO * 0.95, 90.0,
                              a.largo, a.profundidad, &a);

    fprintf(svg, "</svg>\n");
    fclose(svg);
    return lineas;
}

/* ------------------------------------------------- BONO: el Jardinero */

void jardin_iniciar(Jardin *j)
{
    j->cantidad = 0;
}

int jardin_guardar(Jardin *j, Arbol a)
{
    /* BONO (Lab 11): si j->cantidad == JARDIN_MAX, corre todas una posicion
     * hacia abajo (versiones[i - 1] = versiones[i]) y resta 1 a cantidad.
     * Despues: versiones[cantidad] = a; cantidad++; return 1.            */
    (void) j;
    (void) a;
    return 0;
}

int jardin_deshacer(Jardin *j, Arbol *destino)
{
    /* BONO (Lab 11): si esta vacia, return 0. Si no: resta 1 a cantidad,
     * copia versiones[cantidad] en *destino y return 1.                 */
    (void) j;
    (void) destino;
    return 0;
}

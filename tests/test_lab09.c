/* ===========================================================================
 * test_lab09.c  -  Pruebas del Lab 09: la herreria y la formacion.
 *                  NO LO MODIFIQUES: es tu meta y es lo que se corrige.
 * ========================================================================= */

#include <string.h>

#include "prueba.h"
#include "herreria.h"
#include "formacion.h"

/* Recorre la formacion en los dos sentidos y comprueba que cada enlace tenga
 * su pareja (x->sig == y  <=>  y->ant == x) y que cantidad sea correcta. */
static int enlaces_sanos(const Formacion *f)
{
    int n = 0;
    const Miembro *previo = NULL;
    for (const Miembro *m = f->primero; m != NULL; m = m->sig) {
        if (m->ant != previo) {
            return 0;
        }
        previo = m;
        if (++n > 1000) {
            return 0;                  /* un ciclo: la lista no termina */
        }
    }
    return previo == f->ultimo && n == f->cantidad;
}

/* La formacion, leida de adelante hacia atras, separada por comas. */
static void como_texto(const Formacion *f, char *out, int largo)
{
    out[0] = '\0';
    int n = 0;
    for (const Miembro *m = f->primero; m != NULL && n < 50; m = m->sig, n++) {
        if (out[0] != '\0') {
            strncat(out, ",", largo - strlen(out) - 1);
        }
        strncat(out, m->nombre, largo - strlen(out) - 1);
    }
}

int main(void)
{
    char sale[LARGO_PEDIDO];
    char fila[256];

    printf("\n  Pruebas del Lab 09 - La Herreria y la Formacion\n");
    printf("  -----------------------------------------------\n");

    /* ===================== LA COLA ===================== */
    Herreria h;
    herreria_iniciar(&h);

    VERIFICAR(herreria_atender(&h, sale) == 0, "atender una cola vacia devuelve 0");

    VERIFICAR(herreria_encolar(&h, "Espada") == 1, "encolar devuelve 1");
    VERIFICAR(h.head != NULL && h.head == h.tail, "con un pedido, head y tail son el mismo nodo");
    herreria_encolar(&h, "Escudo");
    herreria_encolar(&h, "Casco");
    VERIFICAR(h.cantidad == 3, "despues de 3 encolar, cantidad == 3");
    VERIFICAR(h.tail != NULL && strcmp(h.tail->item, "Casco") == 0 && h.tail->sig == NULL,
              "el tail es el ultimo en llegar y apunta a NULL");

    strcpy(sale, "?");
    VERIFICAR(herreria_atender(&h, sale) == 1 && strcmp(sale, "Espada") == 0,
              "atiende primero al que llego primero (FIFO)");
    herreria_atender(&h, sale);
    VERIFICAR(strcmp(sale, "Escudo") == 0, "el segundo en salir es el segundo en llegar");
    herreria_atender(&h, sale);
    VERIFICAR(h.head == NULL && h.tail == NULL && h.cantidad == 0,
              "al atender el ultimo, head y tail quedan en NULL");

    herreria_encolar(&h, "Arco");
    VERIFICAR(h.head != NULL && h.head == h.tail && strcmp(h.head->item, "Arco") == 0,
              "la cola vaciada se puede volver a usar");

    herreria_encolar(&h, "Un nombre larguisimo que no cabe en treinta y dos");
    VERIFICAR(h.tail != NULL && strlen(h.tail->item) == LARGO_PEDIDO - 1,
              "un nombre largo se corta sin pasarse del arreglo");

    herreria_liberar(&h);
    VERIFICAR(h.head == NULL && h.tail == NULL && h.cantidad == 0,
              "liberar deja la cola vacia");

    /* ===================== LA LISTA DOBLE ===================== */
    Formacion f;
    formacion_iniciar(&f);

    VERIFICAR(formacion_insertar_final(&f, "Ana") == 1, "insertar_final devuelve 1");
    VERIFICAR(f.primero != NULL && f.primero == f.ultimo, "con un miembro, es primero y ultimo");
    formacion_insertar_final(&f, "Beto");
    formacion_insertar_final(&f, "Caro");
    como_texto(&f, fila, sizeof fila);
    VERIFICAR(strcmp(fila, "Ana,Beto,Caro") == 0, "insertar_final respeta el orden: Ana,Beto,Caro");
    VERIFICAR(enlaces_sanos(&f), "cada enlace tiene su pareja (ant y sig cuadran)");
    formacion_insertar_inicio(&f, "Zoe");
    VERIFICAR(enlaces_sanos(&f) && f.cantidad == 4, "insertar_inicio y _final conviven sin romper enlaces");

    VERIFICAR(formacion_contiene(&f, "Beto") == 1, "contiene encuentra a uno que esta");
    VERIFICAR(formacion_contiene(&f, "Pepe") == 0, "contiene no encuentra a uno que no esta");

    VERIFICAR(formacion_eliminar(&f, "Pepe") == 0 && f.cantidad == 4,
              "eliminar a alguien que no esta devuelve 0 y no cambia nada");

    formacion_eliminar(&f, "Beto");                       /* en medio */
    como_texto(&f, fila, sizeof fila);
    VERIFICAR(strcmp(fila, "Zoe,Ana,Caro") == 0 && enlaces_sanos(&f),
              "eliminar en medio reenlaza a los vecinos");

    formacion_eliminar(&f, "Zoe");                        /* el primero */
    VERIFICAR(f.primero != NULL && strcmp(f.primero->nombre, "Ana") == 0
              && f.primero->ant == NULL && enlaces_sanos(&f),
              "eliminar al primero mueve 'primero' y su ant queda en NULL");

    formacion_eliminar(&f, "Caro");                       /* el ultimo */
    VERIFICAR(f.ultimo != NULL && strcmp(f.ultimo->nombre, "Ana") == 0
              && f.ultimo->sig == NULL && enlaces_sanos(&f),
              "eliminar al ultimo mueve 'ultimo' y su sig queda en NULL");

    formacion_eliminar(&f, "Ana");                        /* el unico */
    VERIFICAR(f.primero == NULL && f.ultimo == NULL && f.cantidad == 0,
              "eliminar al unico deja la formacion vacia");
    VERIFICAR(formacion_contiene(&f, "Ana") == 0, "en una formacion vacia no hay nadie");

    formacion_liberar(&f);

    return RESUMEN("Lab 09 (herreria y formacion)");
}

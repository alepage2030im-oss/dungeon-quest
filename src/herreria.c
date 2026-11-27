/* ===========================================================================
 * herreria.c  -  TU TRABAJO del Lab 09: la cola del herrero.
 * ---------------------------------------------------------------------------
 * Orden recomendado: encolar -> atender -> liberar. Despues de cada una:
 * probar.bat  (o make test).
 * ========================================================================= */

#include "herreria.h"

#include <stdio.h>
#include <stdlib.h>    /* malloc, free */
#include <string.h>    /* strncpy */

void herreria_iniciar(Herreria *h)
{
    h->head = NULL;
    h->tail = NULL;
    h->cantidad = 0;
}

int herreria_encolar(Herreria *h, const char *item)
{
    /* TODO (Lab 09):
     *
     * 1. Pide un nodo nuevo:   Pedido *nuevo = malloc(sizeof(Pedido));
     *    Si es NULL, return 0.
     *
     * 2. Copia el nombre SIN pasarte del arreglo:
     *        strncpy(nuevo->item, item, LARGO_PEDIDO - 1);
     *        nuevo->item[LARGO_PEDIDO - 1] = '\0';
     *    y como va al final:   nuevo->sig = NULL;
     *
     * 3. Engancha el nodo. Hay DOS casos:
     *      - cola vacia (h->tail == NULL): el nuevo es head Y tail
     *      - si no: el viejo ultimo apunta al nuevo (h->tail->sig = nuevo)
     *               y el nuevo pasa a ser el tail
     *
     * 4. h->cantidad++ y return 1.
     */
    Pedido *nuevo = malloc(sizeof(Pedido));
    if (nuevo == NULL) {
        return 0;
    }
    strncpy(nuevo->item, item, LARGO_PEDIDO - 1);
    nuevo->item[LARGO_PEDIDO - 1] = '\0';
    nuevo->sig = NULL;

    if (h->tail == NULL) {          /* cola vacia: el nuevo es head Y tail */
        h->head = nuevo;
        h->tail = nuevo;
    } else {                        /* el viejo ultimo apunta al nuevo */
        h->tail->sig = nuevo;
        h->tail = nuevo;
    }
    h->cantidad++;
    return 1;
}

int herreria_atender(Herreria *h, char *destino)
{
    /* TODO (Lab 09):
     *
     * 1. Si la cola esta vacia (h->head == NULL), return 0.
     *
     * 2. Guarda el primero en una variable:   Pedido *viejo = h->head;
     *    Copia su nombre en destino (strncpy + '\0', como en encolar).
     *
     * 3. Avanza el head:   h->head = viejo->sig;
     *    CUIDADO: si con eso la cola quedo vacia (h->head == NULL),
     *    el tail TAMBIEN tiene que ser NULL. Si no, tail apunta a un nodo
     *    que estas a punto de liberar.
     *
     * 4. free(viejo), h->cantidad-- y return 1.
     */
    if (h->head == NULL) {
        return 0;
    }
    Pedido *viejo = h->head;
    strncpy(destino, viejo->item, LARGO_PEDIDO - 1);
    destino[LARGO_PEDIDO - 1] = '\0';

    h->head = viejo->sig;
    if (h->head == NULL) {          /* la cola quedo vacia: tail tambien */
        h->tail = NULL;
    }
    free(viejo);
    h->cantidad--;
    return 1;
}

void herreria_imprimir(const Herreria *h)
{
    if (h->head == NULL) {
        printf("  (no hay pedidos)\n");
        return;
    }
    int i = 1;
    for (const Pedido *p = h->head; p != NULL; p = p->sig) {
        printf("  %d. %s\n", i++, p->item);
    }
}

void herreria_liberar(Herreria *h)
{
    /* TODO (Lab 09):
     *
     * Recorre desde h->head liberando cada nodo. Guarda el siguiente ANTES
     * del free: despues del free ya no puedes leer p->sig.
     *
     *     Pedido *p = h->head;
     *     while (p != NULL) {
     *         Pedido *sig = p->sig;
     *         free(p);
     *         p = sig;
     *     }
     *
     * Al final deja la cola vacia: herreria_iniciar(h);
     */
    Pedido *p = h->head;
    while (p != NULL) {
        Pedido *sig = p->sig;       /* se guarda ANTES del free */
        free(p);
        p = sig;
    }
    herreria_iniciar(h);
}

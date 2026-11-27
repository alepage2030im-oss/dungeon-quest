/* ===========================================================================
 * formacion.c  -  TU TRABAJO del Lab 09: la lista doble.
 * ---------------------------------------------------------------------------
 * formacion_insertar_inicio ya esta hecha: es tu MODELO. Leela con calma
 * antes de escribir insertar_final, que es su espejo.
 * ========================================================================= */

#include "formacion.h"

#include <stdio.h>
#include <stdlib.h>    /* malloc, free */
#include <string.h>    /* strncpy, strcmp */

/* DADA. Pide un miembro nuevo con su nombre y los dos enlaces en NULL. */
static Miembro *nuevo_miembro(const char *nombre)
{
    Miembro *m = malloc(sizeof(Miembro));
    if (m != NULL) {
        strncpy(m->nombre, nombre, LARGO_NOMBRE - 1);
        m->nombre[LARGO_NOMBRE - 1] = '\0';
        m->ant = NULL;
        m->sig = NULL;
    }
    return m;
}

void formacion_iniciar(Formacion *f)
{
    f->primero = NULL;
    f->ultimo = NULL;
    f->cantidad = 0;
}

int formacion_insertar_inicio(Formacion *f, const char *nombre)
{
    Miembro *m = nuevo_miembro(nombre);
    if (m == NULL) {
        return 0;
    }
    if (f->primero == NULL) {          /* formacion vacia: es primero Y ultimo */
        f->primero = m;
        f->ultimo = m;
    } else {                           /* va delante del primero actual */
        m->sig = f->primero;           /* enlace y...                   */
        f->primero->ant = m;           /* ...su pareja                  */
        f->primero = m;
    }
    f->cantidad++;
    return 1;
}

int formacion_insertar_final(Formacion *f, const char *nombre)
{
    /* TODO (Lab 09): el espejo de insertar_inicio.
     *   - pide el miembro con nuevo_miembro(nombre); si es NULL, return 0
     *   - vacia: es primero y ultimo
     *   - si no: va DETRAS del ultimo. Toca el enlace (m->ant = f->ultimo)
     *     y su pareja (f->ultimo->sig = m), y m pasa a ser el ultimo
     *   - cantidad++ y return 1
     */
    Miembro *m = nuevo_miembro(nombre);
    if (m == NULL) {
        return 0;
    }
    if (f->ultimo == NULL) {        /* formacion vacia: primero Y ultimo */
        f->primero = m;
        f->ultimo = m;
    } else {                        /* va detras del ultimo actual */
        m->ant = f->ultimo;         /* enlace y...                 */
        f->ultimo->sig = m;         /* ...su pareja                */
        f->ultimo = m;
    }
    f->cantidad++;
    return 1;
}

int formacion_contiene(const Formacion *f, const char *nombre)
{
    /* TODO (Lab 09): recorre de primero a ultimo con un for, igual que
     * formacion_imprimir, y compara con strcmp(m->nombre, nombre) == 0. */
    for (const Miembro *m = f->primero; m != NULL; m = m->sig) {
        if (strcmp(m->nombre, nombre) == 0) {
            return 1;
        }
    }
    return 0;
}

int formacion_eliminar(Formacion *f, const char *nombre)
{
    /* TODO (Lab 09): es la parte dificil del lab. Dibujala antes.
     *
     * 1. Busca el miembro m con ese nombre. Si no esta, return 0.
     *
     * 2. Desenganchalo. Mira a sus dos vecinos:
     *      - si tiene anterior:  m->ant->sig = m->sig;
     *        si no, era el primero:  f->primero = m->sig;
     *      - si tiene siguiente: m->sig->ant = m->ant;
     *        si no, era el ultimo:   f->ultimo = m->ant;
     *    (Con eso funcionan los 4 casos: en medio, el primero, el ultimo
     *     y el unico. Compruebalo en papel.)
     *
     * 3. free(m), cantidad-- y return 1.
     */
    Miembro *m = f->primero;
    while (m != NULL && strcmp(m->nombre, nombre) != 0) {
        m = m->sig;
    }
    if (m == NULL) {                /* no estaba: no se toca nada */
        return 0;
    }

    if (m->ant != NULL) {
        m->ant->sig = m->sig;       /* el de adelante salta a m */
    } else {
        f->primero = m->sig;        /* m era el primero */
    }
    if (m->sig != NULL) {
        m->sig->ant = m->ant;       /* el de atras salta a m */
    } else {
        f->ultimo = m->ant;         /* m era el ultimo */
    }

    free(m);
    f->cantidad--;
    return 1;
}

void formacion_imprimir(const Formacion *f)
{
    printf("  Adelante -> atras: ");
    for (const Miembro *m = f->primero; m != NULL; m = m->sig) {
        printf("%s%s", m->nombre, m->sig ? " <-> " : "");
    }
    printf("%s\n", f->primero ? "" : "(vacia)");
}

void formacion_imprimir_reversa(const Formacion *f)
{
    printf("  Atras -> adelante: ");
    for (const Miembro *m = f->ultimo; m != NULL; m = m->ant) {
        printf("%s%s", m->nombre, m->ant ? " <-> " : "");
    }
    printf("%s\n", f->ultimo ? "" : "(vacia)");
}

/* en formacion.c */
static void rec(const Miembro *m, const Miembro *primero)
{
    if (m == NULL) {
        return;                      /* caso base: se acabo la fila */
    }
    rec(m->sig, primero);            /* primero baja hasta el final... */
    printf("%s%s", m->nombre,        /* ...e imprime al VOLVER */
           m != primero ? " <-> " : "");
}

void formacion_imprimir_reversa_rec(const Formacion *f)
{
    printf("  Atras -> adelante (rec): ");
    rec(f->primero, f->primero);
    printf("%s\n", f->primero ? "" : "(vacia)");
}

void formacion_liberar(Formacion *f)
{
    Miembro *m = f->primero;
    while (m != NULL) {
        Miembro *sig = m->sig;     /* se guarda ANTES del free */
        free(m);
        m = sig;
    }
    formacion_iniciar(f);
}

/* ===========================================================================
 * test_lab11.c  -  Pruebas del Lab 11: el bosque fractal y la cronica.
 *                  NO LO MODIFIQUES: es tu meta y es lo que se corrige.
 * ---------------------------------------------------------------------------
 * Las pruebas del BONO (el Jardinero) van al final y se cuentan APARTE: no
 * cambian el resultado del lab.
 * ========================================================================= */

#include <stdio.h>
#include <string.h>

#include "prueba.h"
#include "fractal.h"
#include "cronica.h"

#define RUTA_PRUEBA "bin/cronica_prueba.txt"

/* Dibuja una rama en un archivo temporal y deja su texto en 'texto'.
 * Devuelve lo que devolvio fractal_rama. */
static int dibujar(int profundidad, double factor, double angulo, char *texto, int largo_texto)
{
    Arbol a = { profundidad, 100.0, factor, angulo };
    FILE *tmp = tmpfile();
    if (tmp == NULL) {
        texto[0] = '\0';
        return -999;
    }
    int lineas = fractal_rama(tmp, 300.0, 560.0, 90.0, 100.0, profundidad, &a);
    rewind(tmp);
    size_t n = fread(texto, 1, (size_t) largo_texto - 1, tmp);
    texto[n] = '\0';
    fclose(tmp);
    return lineas;
}

/* Cuantas veces aparece 'aguja' en 'texto'. */
static int contar(const char *texto, const char *aguja)
{
    int n = 0;
    for (const char *p = strstr(texto, aguja); p != NULL; p = strstr(p + 1, aguja)) {
        n++;
    }
    return n;
}

/* Lee la primera linea de un archivo (sin el '\n'). */
static void primera_linea(const char *ruta, char *out, int largo)
{
    out[0] = '\0';
    FILE *f = fopen(ruta, "r");
    if (f == NULL) {
        return;
    }
    if (fgets(out, largo, f) != NULL) {
        out[strcspn(out, "\n")] = '\0';
    }
    fclose(f);
}

static int bono_total = 0, bono_bien = 0;
#define BONO(cond, desc)                                                     \
    do {                                                                     \
        bono_total++;                                                        \
        if (cond) { bono_bien++; printf("  OK     (bono) %s\n", (desc)); }   \
        else      { printf("  ...    (bono) %s\n", (desc)); }                \
    } while (0)

static char texto[200000];

int main(void)
{
    printf("\n  ===== Lab 11: el bosque fractal =====\n\n");

    VERIFICAR(dibujar(0, 0.7, 25.0, texto, sizeof(texto)) == 0 && contar(texto, "<line") == 0,
              "profundidad 0 (caso base): no dibuja nada y devuelve 0");
    VERIFICAR(dibujar(1, 0.7, 25.0, texto, sizeof(texto)) == 1, "profundidad 1: solo el tronco, 1 linea");
    VERIFICAR(strstr(texto, "x2=\"300.00\" y2=\"460.00\"") != NULL,
              "el tronco sube 100 px: de (300, 560) a (300, 460)");
    VERIFICAR(dibujar(2, 0.7, 25.0, texto, sizeof(texto)) == 3, "profundidad 2: 3 lineas");
    VERIFICAR(strstr(texto, "x2=\"270.42\" y2=\"396.56\"") != NULL,
              "la hija izquierda: gira +25 grados y mide 70 (llega a 270.42, 396.56)");
    VERIFICAR(strstr(texto, "x2=\"329.58\" y2=\"396.56\"") != NULL,
              "la hija derecha: gira -25 grados (llega a 329.58, 396.56)");
    VERIFICAR(dibujar(3, 0.7, 25.0, texto, sizeof(texto)) == 7, "profundidad 3: 7 lineas");
    VERIFICAR(dibujar(4, 0.7, 25.0, texto, sizeof(texto)) == 15 && contar(texto, "<line") == 15,
              "profundidad 4: devuelve 15 y hay 15 <line> en el archivo");
    VERIFICAR(dibujar(5, 0.7, 25.0, texto, sizeof(texto)) == 31, "profundidad 5: 31 lineas");
    VERIFICAR(dibujar(10, 0.7, 25.0, texto, sizeof(texto)) == 1023, "profundidad 10: 1023 lineas");

    dibujar(2, 0.5, 25.0, texto, sizeof(texto));
    VERIFICAR(strstr(texto, "x2=\"278.87\" y2=\"414.68\"") != NULL,
              "usa a->factor (con 0.5 la hija mide 50), no un 0.7 fijo");
    dibujar(2, 0.7, 40.0, texto, sizeof(texto));
    VERIFICAR(strstr(texto, "x2=\"255.00\" y2=\"406.38\"") != NULL,
              "usa a->angulo (con 40 grados), no un 25 fijo");

    Arbol bosque = { 4, 150.0, 0.7, 25.0 };
    VERIFICAR(fractal_svg("bin/bosque_prueba.svg", bosque) == 15, "fractal_svg con profundidad 4: 15 lineas");
    VERIFICAR(fractal_svg("no_existe/bosque.svg", bosque) == -1, "fractal_svg en una carpeta que no existe: -1");

    printf("\n  ===== Lab 11: la cronica =====\n\n");

    remove(RUTA_PRUEBA);
    VERIFICAR(cronica_contar(RUTA_PRUEBA) == -1, "una cronica que no existe: contar devuelve -1");
    VERIFICAR(cronica_escribir(RUTA_PRUEBA, "Entraste a la posada") == 1, "escribir el primer evento: 1");
    VERIFICAR(cronica_contar(RUTA_PRUEBA) == 1, "despues de un evento: 1 linea");

    char linea[CRONICA_LARGO];
    primera_linea(RUTA_PRUEBA, linea, sizeof(linea));
    VERIFICAR(strcmp(linea, "Entraste a la posada") == 0, "la linea dice exactamente el evento");

    cronica_escribir(RUTA_PRUEBA, "Abriste la mochila");
    cronica_escribir(RUTA_PRUEBA, "Dibujaste el bosque");
    VERIFICAR(cronica_contar(RUTA_PRUEBA) == 3, "tres eventos: 3 lineas (modo \"a\": agrega al final)");
    primera_linea(RUTA_PRUEBA, linea, sizeof(linea));
    VERIFICAR(strcmp(linea, "Entraste a la posada") == 0, "el primer evento sigue ahi (no se borro con \"w\")");

    VERIFICAR(cronica_escribir("no_existe/cronica.txt", "x") == 0,
              "en una carpeta que no existe: devuelve 0 y no se cae");
    remove(RUTA_PRUEBA);
    remove("bin/bosque_prueba.svg");

    int fallas = RESUMEN("Lab 11");

    printf("  ===== Bono: el Jardinero (no cuenta para el resultado) =====\n\n");
    Jardin j;
    Arbol v, x = { 7, 1.0, 0.7, 25.0 };
    jardin_iniciar(&j);
    BONO(jardin_deshacer(&j, &x) == 0 && x.profundidad == 7, "deshacer con la pila vacia: 0, no toca nada");
    for (int i = 1; i <= 3; i++) {
        Arbol a = { i, 100.0, 0.7, 25.0 };
        jardin_guardar(&j, a);
    }
    BONO(j.cantidad == 3, "guardar 3 versiones: cantidad 3");
    BONO(jardin_deshacer(&j, &v) == 1 && v.profundidad == 3, "deshacer devuelve la ULTIMA guardada (3)");
    BONO(jardin_deshacer(&j, &v) == 1 && v.profundidad == 2, "y luego la anterior (2)");
    jardin_iniciar(&j);
    for (int i = 1; i <= 7; i++) {
        Arbol a = { i, 100.0, 0.7, 25.0 };
        jardin_guardar(&j, a);
    }
    BONO(j.cantidad == JARDIN_MAX, "guardar 7 en una pila de 5: quedan 5");
    BONO(j.versiones[0].profundidad == 3, "se olvidaron las dos mas viejas (1 y 2): abajo queda la 3");
    int orden = 1;
    for (int esperado = 7; esperado >= 3; esperado--) {
        if (!jardin_deshacer(&j, &v) || v.profundidad != esperado) {
            orden = 0;
        }
    }
    BONO(orden && j.cantidad == 0, "deshacer 5 veces: 7, 6, 5, 4, 3, y queda vacia");
    printf("\n  Bono: %d de %d\n\n", bono_bien, bono_total);

    return fallas;
}

/* ============================================================================
 *  main.c  —  PROGRAMA PRINCIPAL (el REPL de MiniPython)
 * ----------------------------------------------------------------------------
 *  Aquí empieza la ejecución. Implementa un REPL (Read-Eval-Print Loop):
 *  un bucle que LEE lo que el usuario escribe, lo EVALÚA y muestra resultados.
 *
 *  Funcionamiento: el usuario escribe varias líneas de código. Cuando pulsa
 *  ENTER en una línea VACÍA, se interpreta todo lo acumulado de golpe:
 *      texto  -> parse() -> AST -> evaluate() -> resultado en pantalla
 *
 *  Para salir: escribir  exit  (o cerrar la entrada con Ctrl+Z / Ctrl+D).
 *
 *  Conecta las tres fases del intérprete:
 *      lexer (dentro de parse) -> parser (parse) -> evaluador (evaluate)
 * ============================================================================ */

#include <stdio.h>
#include <string.h>
#include "parser.h"   /* parse()   : texto -> AST */
#include "eval.h"     /* evaluate(): AST  -> ejecución */

int main() {
    printf("MINIPYTHON\n");

    char linea[256];          /* guarda cada línea que escribe el usuario       */
    char buffer[8192] = "";   /* acumula todas las líneas hasta una línea vacía */

    while (1) {
        printf(">>> ");       /* prompt, igual que el intérprete de Python */

        /* Lee una línea desde el teclado. Si no hay más entrada, salimos. */
        if (fgets(linea, sizeof(linea), stdin) == NULL) break;

        /* Si el usuario escribe "exit", terminamos el programa. */
        if (strcmp(linea, "exit\n") == 0) break;

        /* Si la línea está VACÍA (solo ENTER), ejecutamos lo acumulado: */
        if (strcmp(linea, "\n") == 0) {
            AST* tree = parse(buffer);   /* 1) analizar texto -> construir AST */
            evaluate(tree);              /* 2) ejecutar el AST                 */
            freeAST(tree);               /* 3) liberar la memoria del árbol    */
            buffer[0] = '\0';            /* 4) vaciar el buffer para el próximo programa */
            continue;
        }

        /* Si no, seguimos acumulando líneas de código en el buffer. */
        strcat(buffer, linea);
    }
    return 0;
}

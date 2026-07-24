/* ============================================================================
 *  ast.h  —  EL ÁRBOL DE SINTAXIS ABSTRACTA (AST)
 * ----------------------------------------------------------------------------
 *  El AST (Abstract Syntax Tree) es la representación del programa EN FORMA DE
 *  ÁRBOL. Mientras el lexer produce una lista plana de tokens, el parser los
 *  organiza en un árbol que captura la ESTRUCTURA del programa.
 *
 *  Ejemplo: la expresión   2 + 3 * 4   se representa así (respetando que '*'
 *  tiene más prioridad que '+'):
 *
 *            (+)
 *           /   \
 *         2      (*)
 *               /   \
 *              3     4
 *
 *  Luego el EVALUADOR (eval.c) recorre este árbol para EJECUTAR el programa.
 *  Este archivo define el tipo de nodo y las funciones para crear cada nodo.
 * ============================================================================ */

#ifndef AST_H
#define AST_H

/*
 * NodeType: los distintos tipos de nodo que puede haber en el árbol.
 * Se dividen en EXPRESIONES (producen un valor) y SENTENCIAS (hacen algo).
 */
typedef enum {
    NODE_NUM,      /* Un número literal, ej: 42                                  */
    NODE_VAR,      /* El uso de una variable, ej: x                             */
    NODE_BINOP,    /* Operación aritmética binaria: +, -, *, /, %               */
    NODE_COMPARE,  /* Comparación: <, >, <=, >=, ==, !=                         */
    NODE_ASSIGN,   /* Asignación: x = expresión                                 */
    NODE_PRINT,    /* print(expresión)                                          */
    NODE_IF,       /* if (cond) ... else ...                                    */
    NODE_WHILE,    /* while (cond) ...                                          */
    NODE_FOR,      /* for (init; cond; update) ...                              */
    NODE_BLOCK     /* Un bloque { ... } o el programa completo (lista de sentencias) */

} NodeType;

/*
 * AST: la estructura de un NODO del árbol.
 * Es genérica: usa los mismos campos para todos los tipos de nodo, y según
 * el 'type' se interpretan de una u otra manera.
 *
 *   - type   : qué clase de nodo es (de la lista de arriba).
 *   - value  : valor numérico (solo lo usa NODE_NUM).
 *   - name   : nombre (lo usan NODE_VAR y NODE_ASSIGN para la variable).
 *   - op     : el operador como texto ("+", "<=", ...) en BINOP y COMPARE.
 *
 *   Punteros a otros nodos (los "hijos" del árbol). Su significado depende
 *   del tipo de nodo. Resumen de cómo se usan:
 *
 *     left / right         -> operandos en BINOP y COMPARE
 *     right                -> expresión a asignar en ASSIGN
 *     left                 -> expresión a imprimir en PRINT
 *     left/right/third     -> condición / then / else en IF
 *     left/right           -> condición / cuerpo en WHILE
 *     left/right/third/fourth -> init / condición / update / cuerpo en FOR
 *     left                 -> primera sentencia de la lista en BLOCK
 *
 *   - next   : enlaza una sentencia con la SIGUIENTE (lista de sentencias
 *              dentro de un bloque o programa). Forma una lista enlazada.
 */
typedef struct AST{
    NodeType type;
    int value;
    char name[64];
    char op[3];
    struct AST *left;
    struct AST *right;
    struct AST *third;
    struct AST *fourth;
    struct AST *next;
}AST;


/*************** FUNCIONES PARA CREAR NODOS DE EXPRESIÓN ****************/

AST* createNumber(int value);                    /* nodo de número literal      */
AST* createVariable(char *name);                 /* nodo de uso de variable     */
AST* createBinary(char *op,AST *left,AST *right); /* nodo de operación aritmética*/
AST* createCompare(char *op,AST *left,AST *right);/* nodo de comparación         */


/*************** FUNCIONES PARA CREAR NODOS DE SENTENCIA ****************/

AST* createAssign(char *name,AST *expr);                         /* x = expr        */
AST* createPrint(AST *expr);                                     /* print(expr)     */
AST* createIf(AST *condition,AST *thenBranch,AST *elseBranch);   /* if/else         */
AST* createWhile(AST *condition, AST *body);                     /* while           */
AST* createFor(AST *init,AST *condition,AST *update,AST *body);  /* for             */
AST* createBlock(AST *firstStatement);                           /* bloque { ... }  */

/******************** LIBERACIÓN DE MEMORIA ********************/

/* Libera (free) todo el árbol recursivamente para no dejar fugas de memoria. */
void freeAST(AST *node);

#endif

/* ============================================================================
 *  ast.c  —  CONSTRUCCIÓN DE LOS NODOS DEL ÁRBOL (AST)
 * ----------------------------------------------------------------------------
 *  Aquí se implementan las funciones "create..." declaradas en ast.h.
 *  Cada una RESERVA memoria para un nodo nuevo (malloc), lo inicializa y
 *  rellena los campos que correspondan según el tipo de nodo.
 *  El parser (parser.c) llama a estas funciones para ir armando el árbol.
 * ============================================================================ */

#include <stdlib.h>   /* malloc, free -> reservar y liberar memoria */
#include <string.h>   /* strcpy        -> copiar cadenas            */

#include "ast.h"

/*
 * initNode: deja un nodo recién creado en un estado "limpio":
 * todos los punteros a NULL y los datos a cero/vacío. Así evitamos que
 * queden con valores basura de memoria.
 */
static void initNode(AST *n){
    n->left = NULL;
    n->right = NULL;
    n->third = NULL;
    n->fourth = NULL;
    n->next = NULL;

    n->value = 0;
    n->name[0] = '\0';
    n->op[0] = '\0';
}

/******************** EXPRESIONES ********************/

/* Crea un nodo NÚMERO con su valor entero. */
AST* createNumber(int value){
    AST *n = malloc(sizeof(AST));   /* reservamos memoria para el nodo */
    initNode(n);
    n->type = NODE_NUM;
    n->value = value;
    return n;
}

/* Crea un nodo VARIABLE con su nombre. */
AST* createVariable(char *name){
    AST *n = malloc(sizeof(AST));
    initNode(n);
    n->type = NODE_VAR;
    strcpy(n->name, name);
    return n;
}

/* Crea un nodo de OPERACIÓN ARITMÉTICA (left op right), ej: a + b. */
AST* createBinary(char *op, AST *left, AST *right){
    AST *n = malloc(sizeof(AST));
    initNode(n);
    n->type = NODE_BINOP;
    strcpy(n->op, op);   /* guarda "+", "-", "*", "/", "%" */
    n->left = left;
    n->right = right;
    return n;
}

/* Crea un nodo de COMPARACIÓN (left op right), ej: a < b. */
AST* createCompare(char *op, AST *left, AST *right){
    AST *n = malloc(sizeof(AST));
    initNode(n);
    n->type = NODE_COMPARE;
    strcpy(n->op, op);   /* guarda "<", ">", "<=", ">=", "==", "!=" */
    n->left = left;
    n->right = right;
    return n;
}

/******************** SENTENCIAS ********************/

/* Crea un nodo de ASIGNACIÓN:  name = expr.
 * El nombre va en 'name' y la expresión a evaluar en 'right'. */
AST* createAssign(char *name, AST *expr){
    AST *n = malloc(sizeof(AST));
    initNode(n);
    n->type = NODE_ASSIGN;
    strcpy(n->name, name);
    n->right = expr;
    return n;
}

/* Crea un nodo PRINT: la expresión a imprimir va en 'left'. */
AST* createPrint(AST *expr){
    AST *n = malloc(sizeof(AST));
    initNode(n);
    n->type = NODE_PRINT;
    n->left = expr;
    return n;
}

/* Crea un nodo IF:
 *   left  = condición
 *   right = qué hacer si es verdadera (rama "then")
 *   third = qué hacer si es falsa     (rama "else", puede ser NULL) */
AST* createIf(AST *condition,AST *thenBranch,AST *elseBranch){
    AST *n = malloc(sizeof(AST));
    initNode(n);
    n->type = NODE_IF;
    n->left = condition;
    n->right = thenBranch;
    n->third = elseBranch;
    return n;
}

/* Crea un nodo WHILE:
 *   left  = condición del bucle
 *   right = cuerpo que se repite mientras la condición sea verdadera */
AST* createWhile(AST *condition,AST *body){
    AST *n = malloc(sizeof(AST));
    initNode(n);
    n->type = NODE_WHILE;
    n->left = condition;
    n->right = body;
    return n;
}

/* Crea un nodo FOR:
 *   left   = inicialización (ej: i = 0)
 *   right  = condición       (ej: i < 10)
 *   third  = actualización   (ej: i = i + 1)
 *   fourth = cuerpo del bucle */
AST* createFor(AST *init,AST *condition,AST *update,AST *body){
    AST *n = malloc(sizeof(AST));
    initNode(n);
    n->type = NODE_FOR;
    n->left = init;
    n->right = condition;
    n->third = update;
    n->fourth = body;
    return n;
}

/* Crea un nodo BLOQUE:
 *   left = primera sentencia de la lista. Las demás se encadenan con 'next'. */
AST* createBlock(AST *firstStatement){
    AST *n = malloc(sizeof(AST));
    initNode(n);
    n->type = NODE_BLOCK;
    n->left = firstStatement;
    return n;
}

/******************** LIBERACIÓN DE MEMORIA ********************/

/*
 * freeAST: recorre el árbol y libera (free) cada nodo para no dejar
 * "fugas de memoria" (memoria reservada que nunca se devuelve).
 * Combina recursión (para los hijos left/right/third/fourth) con un bucle
 * (para recorrer la lista enlazada de sentencias mediante 'next').
 */
void freeAST(AST *node){
    if (!node) return;       /* si el nodo es NULL no hay nada que liberar */
    AST *next;
    while (node)
    {
        freeAST(node->left);    /* libera recursivamente cada subárbol hijo */
        freeAST(node->right);
        freeAST(node->third);
        freeAST(node->fourth);
        next = node->next;      /* guardamos el siguiente antes de borrar este */
        free(node);            /* liberamos el nodo actual */
        node = next;           /* pasamos al siguiente de la lista */
    }
}

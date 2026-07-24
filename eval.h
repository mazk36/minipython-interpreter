/* ============================================================================
 *  eval.h  —  INTERFAZ DEL EVALUADOR (INTÉRPRETE)
 * ----------------------------------------------------------------------------
 *  El EVALUADOR es la fase FINAL: recorre el AST y EJECUTA el programa.
 *  Es un intérprete del tipo "tree-walking" (recorre el árbol nodo a nodo).
 *  Implementación real en eval.c.
 * ============================================================================ */

#ifndef EVAL_H
#define EVAL_H

#include "ast.h"

/*
 * evaluate: evalúa/ejecuta un nodo del AST.
 *   - Si el nodo es una EXPRESIÓN, devuelve su valor numérico.
 *   - Si el nodo es una SENTENCIA, realiza su efecto (imprimir, asignar,
 *     repetir un bucle, etc.) y normalmente devuelve 0.
 * Funciona de forma recursiva: para evaluar un nodo, antes evalúa sus hijos.
 */
int evaluate(AST* node);

#endif

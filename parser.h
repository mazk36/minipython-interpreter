/* ============================================================================
 *  parser.h  —  INTERFAZ DEL ANALIZADOR SINTÁCTICO (PARSER)
 * ----------------------------------------------------------------------------
 *  El PARSER es la SEGUNDA fase. Toma los tokens que produce el lexer y
 *  verifica que respeten la GRAMÁTICA del lenguaje (el orden correcto de las
 *  cosas). Si todo está bien, construye y devuelve el AST.
 *
 *  Implementación real en parser.c. Aquí solo se expone la función pública.
 * ============================================================================ */

#ifndef PARSER_H
#define PARSER_H

#include "ast.h"   /* parse() devuelve un AST* */

/*
 * parse: analiza un programa COMPLETO (cadena de texto 'source') y devuelve
 * el árbol AST resultante, listo para ser evaluado/ejecutado.
 */
AST* parse(char *source);

#endif

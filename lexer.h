/* ============================================================================
 *  lexer.h  —  INTERFAZ DEL ANALIZADOR LÉXICO (LEXER)
 * ----------------------------------------------------------------------------
 *  El LEXER es la PRIMERA fase del intérprete. Su trabajo es leer el texto
 *  fuente (una cadena de caracteres) y entregarlo "cortado" en TOKENS, uno
 *  por uno, cada vez que se le pide.
 *
 *  Este archivo .h solo declara las dos funciones públicas del lexer; su
 *  implementación real está en lexer.c.
 * ============================================================================ */

#ifndef LEXER_H
#define LEXER_H

#include "token.h"   /* Necesitamos conocer el tipo Token y TokenType */

/*
 * initLexer: prepara el lexer para analizar un nuevo código fuente.
 *   - source: la cadena de texto con el programa a analizar.
 * Debe llamarse UNA vez antes de empezar a pedir tokens.
 */
void initLexer(char* source);

/*
 * getNextToken: devuelve el SIGUIENTE token del código fuente.
 * Es la función principal del análisis léxico: cada llamada avanza por el
 * texto y produce un token nuevo, hasta llegar a TOKEN_EOF (fin del texto).
 */
Token getNextToken();

#endif

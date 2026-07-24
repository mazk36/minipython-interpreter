/* ============================================================================
 *  lexer.c  —  IMPLEMENTACIÓN DEL ANALIZADOR LÉXICO (LEXER)
 * ----------------------------------------------------------------------------
 *  Aquí está la lógica que convierte el TEXTO del programa en TOKENS.
 *  Idea general: mantenemos un "puntero de posición" sobre la cadena y, cada
 *  vez que se llama a getNextToken(), miramos el carácter actual para decidir
 *  qué token formar (un número, un nombre, un operador, etc.).
 * ============================================================================ */

#include <stdio.h>    /* printf  -> para mostrar errores                        */
#include <ctype.h>    /* isspace, isdigit, isalpha, isalnum -> clasificar chars */
#include <string.h>   /* strcpy, strcmp -> copiar y comparar cadenas           */

#include "lexer.h"

/* Variables internas (static = privadas de este archivo) que guardan el
 * ESTADO del lexer mientras recorre el texto. */
static char *src;     /* Apunta al texto fuente completo que estamos leyendo.   */
static int pos;       /* Índice/posición del carácter que estamos mirando ahora.*/

/* Inicializa el lexer: guarda el texto y coloca la posición al inicio (0). */
void initLexer(char *source){
    src = source;
    pos = 0;
}

/* Devuelve el carácter que hay en la posición actual (sin avanzar). */
static char currentChar(){
    return src[pos];
}

/* Avanza una posición hacia el siguiente carácter del texto. */
static void advance(){
    pos++;
}

/*
 * getNextToken: el corazón del lexer.
 * Analiza desde la posición actual y devuelve UN token.
 */
Token getNextToken(){
    Token t;   /* El token que vamos a construir y devolver. */

    /* 1) Saltar todos los espacios en blanco (espacios, tabs, saltos de línea):
     *    no producen tokens, solo separan. */
    while (isspace(currentChar()))
        advance();

    /* 2) Si llegamos al carácter '\0' (fin de cadena), devolvemos TOKEN_EOF. */
    if (currentChar() == '\0'){
        t.type = TOKEN_EOF;
        strcpy(t.lexeme, "EOF");
        return t;
    }

    /* 3) Si el carácter actual es un DÍGITO -> estamos ante un NÚMERO.
     *    Leemos todos los dígitos consecutivos y los juntamos en el lexema. */
    if (isdigit(currentChar()))
    {
        int i = 0;
        while (isdigit(currentChar()))
        {
            t.lexeme[i++] = currentChar();  /* guardamos el dígito  */
            advance();                       /* avanzamos al siguiente */
        }
        t.lexeme[i] = '\0';                  /* cerramos la cadena   */
        t.type = TOKEN_NUM;
        return t;
    }

    /* 4) Si empieza por LETRA o '_' -> es un IDENTIFICADOR o PALABRA CLAVE.
     *    Leemos letras, dígitos y guiones bajos seguidos. */
    if (isalpha(currentChar()) || currentChar() == '_'){
        int i = 0;
        while (isalnum(currentChar()) || currentChar() == '_'){
            t.lexeme[i++] = currentChar();
            advance();
        }
        t.lexeme[i] = '\0';

        /* Comprobamos si la palabra leída es una palabra reservada del lenguaje.
         * Si lo es, le asignamos su tipo especial; si no, es una variable (ID). */
        if (strcmp(t.lexeme, "print") == 0)
            t.type = TOKEN_PRINT;
        else if (strcmp(t.lexeme, "if") == 0)
            t.type = TOKEN_IF;
        else if (strcmp(t.lexeme, "else") == 0)
            t.type = TOKEN_ELSE;
        else if (strcmp(t.lexeme, "while") == 0)
            t.type = TOKEN_WHILE;
        else if (strcmp(t.lexeme, "for") == 0)
            t.type = TOKEN_FOR;
        else
            t.type = TOKEN_ID;   /* No es palabra clave -> es un nombre de variable */

        return t;
    }

    /* 5) Operadores de DOS caracteres. Hay que mirar el carácter actual Y el
     *    siguiente (src[pos+1]) ANTES que los de un solo carácter, porque
     *    "==" empieza igual que "=", "<=" igual que "<", etc. */
    if (currentChar() == '=' && src[pos + 1] == '='){   /* ==  igualdad  */
        t.type = TOKEN_EQ;
        strcpy(t.lexeme, "==");
        advance(); advance();   /* consumimos los dos caracteres */
        return t;
    }
    if (currentChar() == '!' && src[pos + 1] == '='){   /* !=  distinto  */
        t.type = TOKEN_NEQ;
        strcpy(t.lexeme, "!=");
        advance(); advance();
        return t;
    }
    if (currentChar() == '<' && src[pos + 1] == '='){   /* <=  menor/igual */
        t.type = TOKEN_LE;
        strcpy(t.lexeme, "<=");
        advance(); advance();
        return t;
    }
    if (currentChar() == '>' && src[pos + 1] == '='){   /* >=  mayor/igual */
        t.type = TOKEN_GE;
        strcpy(t.lexeme, ">=");
        advance(); advance();
        return t;
    }

    /* 6) Operadores y símbolos de UN solo carácter. */
    switch (currentChar())
    {
    case '+': t.type = TOKEN_PLUS;      strcpy(t.lexeme, "+"); break;
    case '-': t.type = TOKEN_MINUS;     strcpy(t.lexeme, "-"); break;
    case '*': t.type = TOKEN_MUL;       strcpy(t.lexeme, "*"); break;
    case '/': t.type = TOKEN_DIV;       strcpy(t.lexeme, "/"); break;
    case '%': t.type = TOKEN_MOD;       strcpy(t.lexeme, "%"); break;
    case '=': t.type = TOKEN_ASSIGN;    strcpy(t.lexeme, "="); break;  /* '=' simple (no '==') */
    case '<': t.type = TOKEN_LT;        strcpy(t.lexeme, "<"); break;
    case '>': t.type = TOKEN_GT;        strcpy(t.lexeme, ">"); break;
    case '(': t.type = TOKEN_LPAREN;    strcpy(t.lexeme, "("); break;
    case ')': t.type = TOKEN_RPAREN;    strcpy(t.lexeme, ")"); break;
    case '{': t.type = TOKEN_LBRACE;    strcpy(t.lexeme, "{"); break;
    case '}': t.type = TOKEN_RBRACE;    strcpy(t.lexeme, "}"); break;
    case ';': t.type = TOKEN_SEMICOLON; strcpy(t.lexeme, ";"); break;

    default:
        /* Carácter que no pertenece al lenguaje -> error léxico.
         * Lo ignoramos (avanzamos) y volvemos a intentar con el siguiente. */
        printf("Error lexico: caracter '%c' no reconocido\n", currentChar());
        advance();
        return getNextToken();
    }

    advance();   /* Consumimos el carácter del operador de 1 carácter */
    return t;
}

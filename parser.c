/* ============================================================================
 *  parser.c  —  ANALIZADOR SINTÁCTICO (PARSER) por DESCENSO RECURSIVO
 * ============================================================================
 *
 *  ¿QUÉ ES UN PARSER?
 *  ------------------
 *  El lexer (lexer.c) ya partió el texto en TOKENS, pero esos tokens son una
 *  lista PLANA, sin estructura. El parser toma esa lista y la organiza en un
 *  ÁRBOL (AST), comprobando de paso que el código tenga sentido gramatical.
 *
 *      texto  --lexer-->  tokens (lista plana)  --parser-->  árbol (AST)
 *
 *  Ejemplo:   x = 2 + 3 * 4
 *  El parser entiende que primero va 3*4 y produce este árbol:
 *
 *          (=)
 *         /   \
 *        x    (+)
 *            /   \
 *           2    (*)
 *               /   \
 *              3     4
 *
 *
 *  ¿QUÉ ES "DESCENSO RECURSIVO"?
 *  -----------------------------
 *  Es la técnica usada aquí. La gramática del lenguaje se traduce a FUNCIONES:
 *  una función por cada "regla". Esas funciones se llaman unas a otras, y a
 *  veces a sí mismas (recursión). El ORDEN en que se llaman es lo que define
 *  la PRECEDENCIA (qué operador se calcula antes).
 *
 *  Cadena de llamadas, de MENOR a MAYOR prioridad:
 *
 *     comparison()  ->  expr()  ->  term()  ->  factor()
 *     (< > == != ...)   (+ -)       (* / %)     (números, variables, parénts.)
 *
 *  factor() (el nivel más profundo) puede contener "( comparison )", lo que
 *  reinicia el ciclo y permite anidar expresiones tan complejas como quieras.
 *
 *
 *  NOTA PARA QUIEN VIENE DE JAVA:
 *  ------------------------------
 *  - "static" delante de una función = función PRIVADA de este archivo
 *    (algo parecido a un método private). Solo parse() es pública.
 *  - Aquí no hay objetos; trabajamos con punteros a structs (AST*).
 *  - Las cadenas se copian con strcpy() y se comparan con strcmp(), NO con
 *    = ni ==, porque en C un texto es un arreglo de caracteres, no un objeto.
 * ============================================================================ */

#include <stdlib.h>   /* atoi (texto->entero), exit (terminar el programa) */
#include <string.h>   /* strcpy (copiar cadenas)                           */
#include <stdio.h>    /* printf (mensajes de error)                        */

#include "parser.h"
#include "lexer.h"

/* ----------------------------------------------------------------------------
 * 'current' = el token que estamos mirando AHORA mismo.
 * En la jerga de parsers se le llama "lookahead" (el token de adelanto):
 * el parser SIEMPRE decide qué hacer mirando este único token.
 * Es una variable global (static) para que todas las funciones la compartan
 * sin tener que pasarla como parámetro una y otra vez.
 * -------------------------------------------------------------------------- */
static Token current;

/* ----------------------------------------------------------------------------
 * DECLARACIONES ADELANTADAS ("forward declarations").
 * Como estas funciones se llaman entre sí (por ejemplo, factor() usa
 * comparison(), pero comparison() está definida más abajo), hay que avisarle
 * al compilador de C que existen ANTES de usarlas. Es solo la firma; el cuerpo
 * viene después. (En Java no hace falta porque el compilador ve toda la clase
 * de golpe; en C se lee de arriba hacia abajo.)
 * -------------------------------------------------------------------------- */
static AST* comparison();
static AST* statement();
static AST* program();
static AST* block();
static AST* ifStatement();
static AST* whileStatement();
static AST* forStatement();

/* ----------------------------------------------------------------------------
 * eat: la herramienta MÁS USADA del parser. Hace dos cosas:
 *   1) Verifica que el token actual sea del tipo que ESPERAMOS.
 *   2) Si coincide, avanza pidiéndole al lexer el siguiente token.
 *
 * Si NO coincide, significa que el código está mal escrito (error de
 * sintaxis) y el programa termina con exit(1).
 *
 * El nombre "eat" (comer) es una convención: "consumimos/nos comemos" el token
 * actual porque ya lo procesamos y pasamos al siguiente.
 *
 * Ejemplo: si esperamos un '(' después de 'print', llamamos eat(TOKEN_LPAREN).
 *   - si de verdad hay un '(', perfecto, avanzamos.
 *   - si hay otra cosa, es un error de sintaxis.
 * -------------------------------------------------------------------------- */
static void eat(TokenType type){
    if(current.type != type){
        printf("Error de sintaxis\n");
        exit(1);                 /* aborta todo el programa */
    }
    current = getNextToken();    /* pide el siguiente token al lexer */
}

/* ----------------------------------------------------------------------------
 * factor: el LADRILLO MÁS BÁSICO de una expresión, el nivel más profundo.
 * Un "factor" es una de estas cuatro cosas:
 *      1) un menos unario:   -algo        (un número negativo)
 *      2) un número:         42
 *      3) una variable:      x
 *      4) una expresión entre paréntesis:   ( ... )
 *
 * Tiene la MÁXIMA prioridad: los paréntesis y los valores sueltos se resuelven
 * antes que cualquier operación.
 * -------------------------------------------------------------------------- */
static AST* factor()
{
    AST *node;

    /* CASO 1: menos unario (signo negativo), por ejemplo  -5
     * Truco: no creamos un tipo de nodo especial para "negativo"; lo
     * representamos como una resta:  -5  se modela como  (0 - 5).
     * Así reutilizamos el nodo de resta que ya existe. */
    if(current.type == TOKEN_MINUS){
        eat(TOKEN_MINUS);
        return createBinary("-", createNumber(0), factor());
        /*                          ^^^^^^^^^^^^^^  ^^^^^^^^
         *                          el cero (0)     lo que viene después del - */
    }

    /* CASO 2: un número literal, por ejemplo  42 */
    if(current.type == TOKEN_NUM){
        int value = atoi(current.lexeme);  /* atoi: convierte el texto "42" al entero 42 */
        eat(TOKEN_NUM);                     /* consumimos el número */
        return createNumber(value);         /* creamos el nodo de número */
    }

    /* CASO 3: una variable, por ejemplo  x  (aquí se LEE su valor) */
    if(current.type == TOKEN_ID){
        char name[64];
        strcpy(name, current.lexeme);       /* guardamos el nombre antes de avanzar */
        eat(TOKEN_ID);                       /* consumimos el identificador */
        return createVariable(name);         /* nodo que representa "usar la variable x" */
    }

    /* CASO 4: una expresión entre paréntesis, por ejemplo  ( 2 + 3 )
     * Volvemos a llamar a comparison() (el nivel MÁS ALTO). Esto es lo que
     * permite anidar: dentro de unos paréntesis cabe cualquier expresión. */
    if(current.type == TOKEN_LPAREN){
        eat(TOKEN_LPAREN);          /* consumimos el '(' */
        node = comparison();        /* analizamos lo de dentro */
        eat(TOKEN_RPAREN);          /* exigimos y consumimos el ')' */
        return node;
    }

    /* Si el token actual no encaja en ninguno de los 4 casos, la expresión
     * está mal formada (por ejemplo, dos operadores seguidos: 2 + * 3). */
    printf("Factor inesperado\n");
    exit(1);
}

/* ----------------------------------------------------------------------------
 * term: el nivel de MULTIPLICACIÓN, DIVISIÓN y MÓDULO  (*  /  %).
 * Estos operadores tienen MÁS prioridad que + y -, por eso viven en un nivel
 * "más profundo" (más cerca de factor) en la cadena de llamadas.
 *
 * Patrón típico de este parser:
 *   1) lee un factor inicial (el lado izquierdo),
 *   2) MIENTRAS el siguiente token sea * / o %, sigue encadenando.
 *
 * Ejemplo:  2 * 3 * 4  se procesa así (asociatividad por la IZQUIERDA):
 *   - node = 2
 *   - ve '*', node = (2 * 3)
 *   - ve '*', node = ((2 * 3) * 4)
 * -------------------------------------------------------------------------- */
static AST* term(){
    AST *node = factor();          /* el primer operando */

    while(current.type==TOKEN_MUL || current.type==TOKEN_DIV || current.type==TOKEN_MOD){
        char op[3];
        strcpy(op, current.lexeme);   /* guardamos cuál operador es: "*", "/" o "%" */

        /* Consumimos el operador que sea */
        if(current.type==TOKEN_MUL)      eat(TOKEN_MUL);
        else if(current.type==TOKEN_DIV) eat(TOKEN_DIV);
        else                             eat(TOKEN_MOD);

        /* El resultado acumulado (node) pasa a ser el lado IZQUIERDO de la
         * nueva operación, y leemos otro factor para el lado derecho.
         * Por eso la operación queda asociada hacia la izquierda. */
        node = createBinary(op, node, factor());
    }
    return node;
}

/* ----------------------------------------------------------------------------
 * expr: el nivel de SUMA y RESTA  (+  -).
 * Menor prioridad que * / %, por eso está "por encima" de term().
 * Mismo patrón: lee un term y, mientras vea + o -, sigue encadenando.
 *
 * Como expr() llama a term(), y term() resuelve primero * y /, se garantiza
 * que en  2 + 3 * 4  el  3 * 4  ya esté hecho antes de sumarle el 2.
 * -------------------------------------------------------------------------- */
static AST* expr(){
    AST *node = term();

    while(current.type==TOKEN_PLUS || current.type==TOKEN_MINUS){
        char op[2];
        op[0]=current.lexeme[0];   /* el carácter '+' o '-' */
        op[1]='\0';                /* '\0' = marca de fin de cadena en C */

        if(current.type==TOKEN_PLUS) eat(TOKEN_PLUS);
        else                         eat(TOKEN_MINUS);

        node = createBinary(op, node, term());
    }
    return node;
}

/* ----------------------------------------------------------------------------
 * comparison: el nivel de COMPARACIONES  (< > <= >= == !=).
 * Es la prioridad MÁS BAJA de las expresiones: primero se calcula toda la
 * aritmética (expr) y al final se comparan los resultados.
 *
 * Ejemplo:  2 + 3 < 10
 *   - primero expr() resuelve el lado izquierdo: (2 + 3) = nodo suma
 *   - ve '<', así que crea un nodo de comparación entre (2+3) y 10.
 *
 * Una comparación devuelve 1 (verdadero) o 0 (falso) cuando se evalúe.
 * -------------------------------------------------------------------------- */
static AST* comparison(){
    AST *node = expr();

    while(
        current.type==TOKEN_LT || current.type==TOKEN_GT ||
        current.type==TOKEN_LE || current.type==TOKEN_GE ||
        current.type==TOKEN_EQ || current.type==TOKEN_NEQ){
        char op[3];
        strcpy(op, current.lexeme);   /* "<", ">", "<=", ">=", "==" o "!=" */
        TokenType t = current.type;
        eat(t);                        /* consumimos el comparador */
        node = createCompare(op, node, expr());
    }
    return node;
}

/* ============================================================================
 *  A PARTIR DE AQUÍ: SENTENCIAS (statements)
 *  Una EXPRESIÓN produce un valor (2+3 vale 5). Una SENTENCIA hace ALGO
 *  (asignar, imprimir, repetir, decidir). Estas funciones construyen los
 *  nodos de cada estructura del lenguaje.
 * ============================================================================ */

/* ----------------------------------------------------------------------------
 * assignment: una ASIGNACIÓN  ->  nombre = expresión
 * Ejemplo:  x = 10 + 2
 * Estructura esperada de tokens:   ID  '='  <expresión>
 * -------------------------------------------------------------------------- */
static AST* assignment(){
    char name[64];
    strcpy(name, current.lexeme);   /* el nombre de la variable (lado izquierdo del =) */
    eat(TOKEN_ID);                  /* consumimos el nombre */
    eat(TOKEN_ASSIGN);              /* exigimos y consumimos el '=' */
    AST *value = comparison();      /* analizamos todo lo que va a la derecha del = */
    return createAssign(name, value);
}

/* ----------------------------------------------------------------------------
 * printStatement: la instrucción  ->  print( expresión )
 * Estructura esperada:   'print'  '('  <expresión>  ')'
 * -------------------------------------------------------------------------- */
static AST* printStatement(){
    eat(TOKEN_PRINT);            /* consumimos 'print' */
    eat(TOKEN_LPAREN);           /* consumimos '(' */
    AST *expr = comparison();    /* lo que queremos imprimir */
    eat(TOKEN_RPAREN);           /* consumimos ')' */
    return createPrint(expr);
}

/* ----------------------------------------------------------------------------
 * statement: el "DISTRIBUIDOR" (dispatcher) de sentencias.
 * Mira el token actual y decide QUÉ tipo de sentencia viene, delegando en la
 * función especializada. Es como un switch sobre el primer token de la línea.
 *
 * (Parecido a un switch en Java sobre el tipo de instrucción.)
 * -------------------------------------------------------------------------- */
static AST* statement(){
    AST *node = NULL;
    switch(current.type){
        case TOKEN_PRINT:  node = printStatement();  break;  /* print(...)        */
        case TOKEN_ID:     node = assignment();      break;  /* variable = ...    */
        case TOKEN_IF:     node = ifStatement();     break;  /* if (...) ...      */
        case TOKEN_WHILE:  node = whileStatement();  break;  /* while (...) ...   */
        case TOKEN_FOR:    node = forStatement();    break;  /* for (...) ...     */
        case TOKEN_LBRACE: node = block();           break;  /* { ... }           */
        default:
            /* El token actual no puede iniciar ninguna sentencia válida. */
            printf("Sentencia invalida\n");
            exit(1);
    }
    return node;
}

/* ----------------------------------------------------------------------------
 * block: un BLOQUE de código entre llaves  { sentencia  sentencia  ... }
 * Lee sentencias una tras otra hasta encontrar la llave de cierre '}'.
 *
 * IMPORTANTE: las sentencias NO se guardan en un array, sino en una LISTA
 * ENLAZADA usando el campo 'next' de cada nodo (cada sentencia "apunta" a la
 * siguiente). 'first' recuerda el inicio de la lista y 'last' el final, para
 * poder ir enganchando cada nueva sentencia al final en O(1).
 *
 *   first -> [stmt1] -> [stmt2] -> [stmt3] -> NULL
 *                                     ^last
 * -------------------------------------------------------------------------- */
static AST* block(){
    eat(TOKEN_LBRACE);           /* consumimos '{' */
    AST *first = NULL;           /* primera sentencia de la lista        */
    AST *last  = NULL;           /* última añadida (para enganchar la siguiente) */

    /* Seguimos leyendo mientras no aparezca '}' ni se acabe el archivo. */
    while(current.type != TOKEN_RBRACE && current.type != TOKEN_EOF){
        AST *stmt = statement();             /* leemos una sentencia */
        if(current.type == TOKEN_SEMICOLON)  /* el ';' al final es OPCIONAL */
            eat(TOKEN_SEMICOLON);

        if(first == NULL){           /* ¿es la primera sentencia del bloque? */
            first = stmt;
            last  = stmt;
        }else{                       /* si no, la enganchamos al final de la lista */
            last->next = stmt;
            last = stmt;
        }
    }
    eat(TOKEN_RBRACE);           /* exigimos y consumimos '}' */
    return createBlock(first);   /* envolvemos la lista en un nodo BLOQUE */
}

/* ----------------------------------------------------------------------------
 * ifStatement: el condicional  ->  if (condición) sentencia [else sentencia]
 * El bloque 'else' es OPCIONAL (puede no estar).
 *
 * Estructura:   'if' '(' <condición> ')' <sentencia>  [ 'else' <sentencia> ]
 * -------------------------------------------------------------------------- */
static AST* ifStatement(){
    eat(TOKEN_IF);
    eat(TOKEN_LPAREN);
    AST *condition = comparison();   /* la condición que va entre paréntesis */
    eat(TOKEN_RPAREN);
    AST *thenBranch = statement();   /* qué ejecutar si la condición es VERDADERA */

    AST *elseBranch = NULL;          /* por defecto no hay else */
    if(current.type == TOKEN_ELSE){  /* ¿viene un 'else'? (opcional) */
        eat(TOKEN_ELSE);
        elseBranch = statement();    /* qué ejecutar si es FALSA */
    }
    return createIf(condition, thenBranch, elseBranch);
}

/* ----------------------------------------------------------------------------
 * whileStatement: el bucle  ->  while (condición) sentencia
 * Mientras la condición sea verdadera, se repite la sentencia (el cuerpo).
 *
 * Estructura:   'while' '(' <condición> ')' <sentencia>
 * -------------------------------------------------------------------------- */
static AST* whileStatement(){
    eat(TOKEN_WHILE);
    eat(TOKEN_LPAREN);
    AST *condition = comparison();   /* condición del bucle */
    eat(TOKEN_RPAREN);
    AST *body = statement();         /* cuerpo que se repite */
    return createWhile(condition, body);
}

/* ----------------------------------------------------------------------------
 * forStatement: el bucle clásico  ->  for (init; condición; update) cuerpo
 * Igual que el for de Java/C:
 *      init      -> se ejecuta UNA vez al principio        (ej: i = 0)
 *      condición -> se revisa antes de cada vuelta         (ej: i < 10)
 *      update    -> se ejecuta al final de cada vuelta     (ej: i = i + 1)
 *
 * Las TRES partes son OPCIONALES: pueden ir vacías. Por eso antes de cada una
 * se comprueba si lo que viene es directamente el ';' o el ')'.
 *
 * Estructura:  'for' '(' [init] ';' [cond] ';' [update] ')' <cuerpo>
 * -------------------------------------------------------------------------- */
static AST* forStatement(){
    eat(TOKEN_FOR);
    eat(TOKEN_LPAREN);

    /* --- parte 1: inicialización (opcional) --- */
    AST *init = NULL;
    if(current.type != TOKEN_SEMICOLON){   /* si NO es ';' de inmediato, hay init */
        init = statement();
    }
    eat(TOKEN_SEMICOLON);                  /* el primer ';' es obligatorio */

    /* --- parte 2: condición (opcional) --- */
    AST *condition = NULL;
    if(current.type != TOKEN_SEMICOLON){
        condition = comparison();
    }
    eat(TOKEN_SEMICOLON);                  /* el segundo ';' es obligatorio */

    /* --- parte 3: actualización (opcional) --- */
    AST *update = NULL;
    if(current.type != TOKEN_RPAREN){      /* si NO es ')' ya, hay update */
        update = statement();
    }
    eat(TOKEN_RPAREN);

    /* --- cuerpo del bucle --- */
    AST *body = statement();
    return createFor(init, condition, update, body);
}

/* ----------------------------------------------------------------------------
 * program: la regla de MÁS ALTO NIVEL. Un programa completo es una secuencia
 * de sentencias hasta el final del texto (TOKEN_EOF).
 *
 * Funciona EXACTAMENTE igual que block(), pero en vez de parar en '}' para
 * aquí cuando se acaba el archivo (EOF). También arma una lista enlazada de
 * sentencias con 'next' y la envuelve en un nodo BLOQUE.
 * -------------------------------------------------------------------------- */
static AST* program(){
    AST *first = NULL;
    AST *last  = NULL;

    while(current.type != TOKEN_EOF){        /* hasta el fin del texto */
        AST *stmt = statement();
        if(current.type == TOKEN_SEMICOLON)  /* ';' opcional entre sentencias */
            eat(TOKEN_SEMICOLON);

        if(first == NULL){
            first = stmt;
            last  = stmt;
        }else{
            last->next = stmt;
            last = stmt;
        }
    }
    return createBlock(first);
}

/* ----------------------------------------------------------------------------
 * parse: la ÚNICA función pública (la que llama main.c). Pone todo en marcha:
 *   1) initLexer(source) -> prepara el lexer con el texto a analizar.
 *   2) current = getNextToken() -> carga el PRIMER token (arranca el lookahead).
 *   3) program() -> analiza todo y devuelve el árbol AST completo.
 *
 * Ese AST devuelto es justo lo que después recibe evaluate() (en eval.c) para
 * ejecutar el programa.
 * -------------------------------------------------------------------------- */
AST* parse(char *source){
    initLexer(source);
    current = getNextToken();   /* sin esto, 'current' estaría vacío al empezar */
    return program();
}

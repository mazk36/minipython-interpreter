/* ============================================================================
 *  token.h  —  DEFINICIÓN DE LOS "TOKENS" (las piezas mínimas del lenguaje)
 * ----------------------------------------------------------------------------
 *  Un TOKEN es la unidad más pequeña con significado dentro del código fuente.
 *  Por ejemplo, en la línea:   x = 10 + 2;
 *  los tokens son:   [x] [=] [10] [+] [2] [;]
 *
 *  El LEXER (analizador léxico) lee el texto carácter por carácter y lo
 *  convierte en una secuencia de estos tokens. Este archivo solo declara
 *  QUÉ tipos de token existen y cómo se representa un token en memoria.
 * ============================================================================ */

#ifndef TOKEN_H        /* Estas 3 líneas (#ifndef/#define ... #endif) son un      */
#define TOKEN_H        /* "include guard": evitan que el archivo se incluya dos   */
                       /* veces y cause errores de doble definición.              */

/*
 * TokenType: enumeración (lista de constantes) con TODOS los tipos de token
 * que el lenguaje MiniPython reconoce. Internamente cada nombre es un número
 * (TOKEN_NUM = 0, TOKEN_ID = 1, ...), pero usamos los nombres para que el
 * código sea legible.
 */
typedef enum {
    TOKEN_NUM,        /* Un número entero, ej: 10, 42, 0                         */
    TOKEN_ID,         /* Un identificador (nombre de variable), ej: x, total    */
    TOKEN_PLUS,       /* El símbolo  +                                          */
    TOKEN_MINUS,      /* El símbolo  -                                          */
    TOKEN_MUL,        /* El símbolo  *                                          */
    TOKEN_DIV,        /* El símbolo  /                                          */
    TOKEN_MOD,        /* El símbolo  %  (resto de la división)                  */
    TOKEN_ASSIGN,     /* El símbolo  =  (asignación: guardar un valor)          */
    TOKEN_EQ,         /* El operador ==  (comparación: ¿son iguales?)           */
    TOKEN_NEQ,        /* El operador !=  (¿son distintos?)                      */
    TOKEN_LT,         /* El operador <   (menor que)                            */
    TOKEN_GT,         /* El operador >   (mayor que)                            */
    TOKEN_LE,         /* El operador <=  (menor o igual)                        */
    TOKEN_GE,         /* El operador >=  (mayor o igual)                        */
    TOKEN_PRINT,      /* La palabra clave  print  (imprimir en pantalla)        */
    TOKEN_IF,         /* La palabra clave  if     (condicional)                 */
    TOKEN_ELSE,       /* La palabra clave  else   (rama alternativa del if)     */
    TOKEN_WHILE,      /* La palabra clave  while  (bucle mientras)              */
    TOKEN_FOR,        /* La palabra clave  for    (bucle for)                   */
    TOKEN_LPAREN,     /* El paréntesis izquierdo  (                             */
    TOKEN_RPAREN,     /* El paréntesis derecho    )                             */
    TOKEN_LBRACE,     /* La llave izquierda  {   (inicio de bloque de código)   */
    TOKEN_RBRACE,     /* La llave derecha    }   (fin de bloque de código)      */
    TOKEN_SEMICOLON,  /* El punto y coma  ;  (separa/termina sentencias)        */
    TOKEN_EOF         /* "End Of File": marca el final del código fuente        */

} TokenType;

/*
 * Token: estructura que representa un token concreto ya leído.
 *   - type   : QUÉ tipo de token es (uno de los de arriba).
 *   - lexeme : el texto literal que lo originó (ej: "10", "x", "+", "while").
 *              Se guarda en un arreglo de 64 caracteres como máximo.
 */
typedef struct {
    TokenType type;
    char lexeme[64];
} Token;

#endif   /* Cierre del include guard */

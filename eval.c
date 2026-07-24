/* ============================================================================
 *  eval.c  —  EVALUADOR / INTÉRPRETE (ejecuta el AST)
 * ----------------------------------------------------------------------------
 *  Esta es la fase que realmente HACE FUNCIONAR el programa. Recibe el árbol
 *  (AST) construido por el parser y lo recorre nodo por nodo, calculando
 *  valores y ejecutando sentencias (es un intérprete "tree-walking").
 *
 *  Para recordar el valor de las variables se usa una TABLA DE SÍMBOLOS:
 *  un arreglo simple de pares (nombre, valor).
 * ============================================================================ */

#include <stdio.h>    /* printf */
#include <stdlib.h>   /* exit   */
#include <string.h>   /* strcmp, strcpy */

#include "eval.h"

/* ---- TABLA DE SÍMBOLOS: almacena las variables y sus valores ---- */
typedef struct {
    char name[64];   /* nombre de la variable */
    int value;       /* valor actual          */
} Symbol;

static Symbol table[100];  /* hasta 100 variables distintas */
static int count = 0;      /* cuántas variables hay guardadas */

/*
 * setVar: guarda (o actualiza) el valor de una variable.
 *   - Si la variable YA existe, sobreescribe su valor.
 *   - Si NO existe, la añade al final de la tabla.
 */
static void setVar(char* name, int value){
    for(int i=0; i<count; i++){
        if(strcmp(table[i].name, name)==0){   /* ya existe -> actualizar */
            table[i].value = value;
            return;
        }
    }
    /* no existía -> crear nueva entrada */
    strcpy(table[count].name, name);
    table[count].value = value;
    count++;
}

/*
 * getVar: devuelve el valor de una variable por su nombre.
 * Si la variable no fue definida todavía, devuelve 0 (valor por defecto).
 */
static int getVar(char* name){
    for(int i=0; i<count; i++){
        if(strcmp(table[i].name, name)==0)
            return table[i].value;
    }
    return 0;
}

/*
 * evaluate: función central. Según el TIPO del nodo, hace una cosa u otra.
 * Llama a sí misma recursivamente para evaluar los nodos hijos.
 */
int evaluate(AST *node){
    if(node == NULL)
        return 0;   /* un nodo vacío no produce nada */

    switch(node->type){

        /* --- EXPRESIONES (devuelven un valor) --- */

        case NODE_NUM:                 /* número literal -> su propio valor */
            return node->value;

        case NODE_VAR:                 /* variable -> buscamos su valor en la tabla */
            return getVar(node->name);

        case NODE_BINOP:               /* operación aritmética */
        {
            int l = evaluate(node->left);    /* evalúa operando izquierdo */
            int r = evaluate(node->right);   /* evalúa operando derecho   */

            /* Protección contra división o módulo por cero. */
            if(strcmp(node->op,"/")==0 || strcmp(node->op,"%")==0) {
                if(r == 0) {
                    printf("Error: division/modulo por cero\n");
                    exit(1);
                }
            }
            if(strcmp(node->op,"+")==0) return l+r;
            if(strcmp(node->op,"-")==0) return l-r;
            if(strcmp(node->op,"*")==0) return l*r;
            if(strcmp(node->op,"/")==0) return l/r;
            if(strcmp(node->op,"%")==0) return l%r;
            return 0;
        }

        case NODE_COMPARE:             /* comparación -> devuelve 1 (verdadero) o 0 (falso) */
        {
            int l = evaluate(node->left);
            int r = evaluate(node->right);
            if(strcmp(node->op,"<")==0)  return l<r;
            if(strcmp(node->op,">")==0)  return l>r;
            if(strcmp(node->op,"<=")==0) return l<=r;
            if(strcmp(node->op,">=")==0) return l>=r;
            if(strcmp(node->op,"==")==0) return l==r;
            if(strcmp(node->op,"!=")==0) return l!=r;
            return 0;
        }

        /* --- SENTENCIAS (producen un efecto) --- */

        case NODE_ASSIGN:              /* x = expr : calcula la expr y la guarda */
        {
            int value = evaluate(node->right);
            setVar(node->name, value);
            return value;
        }

        case NODE_PRINT:               /* print(expr) : calcula y muestra en pantalla */
        {
            int value = evaluate(node->left);
            printf("%d\n", value);
            return value;
        }

        case NODE_BLOCK:               /* bloque : ejecuta sus sentencias en orden */
        {
            AST *current = node->left;        /* primera sentencia */
            while(current != NULL){
                evaluate(current);            /* ejecuta la sentencia actual */
                current = current->next;      /* pasa a la siguiente (lista enlazada) */
            }
            return 0;
        }

        case NODE_IF:                  /* if/else */
        {
            if(evaluate(node->left)){          /* si la condición es verdadera (≠ 0) */
                evaluate(node->right);         /*   -> ejecuta la rama "then"        */
            }else{
                if(node->third != NULL)        /* si hay "else" */
                    evaluate(node->third);     /*   -> lo ejecuta */
            }
            return 0;
        }

        case NODE_WHILE:               /* while : repite mientras la condición sea verdadera */
        {
            while(evaluate(node->left)){
                evaluate(node->right);         /* cuerpo del bucle */
            }
            return 0;
        }

        case NODE_FOR:                 /* for (init; cond; update) cuerpo */
        {
            evaluate(node->left);              /* 1) inicialización (una sola vez) */
            while (evaluate(node->right)){     /* 2) mientras la condición sea verdadera */
                evaluate(node->fourth);        /* 3) ejecuta el cuerpo */
                evaluate(node->third);         /* 4) ejecuta la actualización */
            }
            return 0;
        }

        default:
            return 0;
    }
}

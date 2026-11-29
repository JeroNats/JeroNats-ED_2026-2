// Hernandez Espinosa Jose Jeronimo
// 2212321

#include "Infix.h"
#include "Nodo.h"
#include "Pila.h"
#include "Arbol.h"
#include <stdlib.h>
#include <stdio.h>

void limpiarEspacios(char origen[], char destino[]){
    int i = 0, j = 0;
    while(origen[i] != '\0'){
        if(origen[i] != ' ' && origen[i] != '\t' && origen[i] != '\n' && origen[i] != '\r'){
            destino[j] = origen[i];
            j++;
        }
        i++;
    }
    destino[j] = '\0';
}

int validarParentesis(char infix[]){
    PilaAR *pilaAux = crearPilaAR();
    int i = 0;

    while(infix[i] != '\0'){
        if(infix[i] == '('){
            NodoArbol *nodoAux = crearNodo('(');
            pushPilaAR(pilaAux, nodoAux);
        }else if(infix[i] == ')'){
            if(pilaAux->cantidad == 0){
                free(pilaAux);
                return 0;
            }
            NodoArbol *nodoBorrar = popPilaAR(pilaAux);
            free(nodoBorrar);
        }
        i++;
    }

    int valido = 0;
    if(pilaAux->cantidad == 0){ valido = 1; }
    else{ valido = 0; }

    liberarPilaAR(pilaAux);
    return valido;
}

int validarOperadoresBinarios(char infix[]){
    int i = 0;
    char prev = '\0';

    if(infix[0] == '\0'){ return 0; }
    if(esOperador(infix[0]) == 1){ return 0; }

    while(infix[i] != '\0'){
        char actual = infix[i];

        if(esOperador(actual) == 1){
            if(esOperando(prev) == 0 && prev != ')'){ return 0; }
        }else if(esOperando(actual) == 1){
            if(esOperando(prev) == 1 || prev == ')'){ return 0; }
        }else if(actual == '('){
            if(esOperando(prev) == 1 || prev == ')'){ return 0; }
        }else if(actual == ')'){
            if(esOperando(prev) == 0 && prev != ')'){ return 0; }
        }else{ return 0; }

        prev = actual;
        i++;
    }

    if(esOperador(prev) == 1){ return 0; }

    return 1;
}

int validarExpresion(char infix[]){
    if(validarParentesis(infix) == 0){
        printf("\nError de sintaxis: Los parentesis no estan balanceados.\n");
        return 0;
    }
    if(validarOperadoresBinarios(infix) == 0){
        printf("\nError de sintaxis: Todos los operadores deben ser binarios (operando izquierdo y derecho validos).\n");
        return 0;
    }
    return 1;
}

void infix_a_postfix(char infix[], char postfix[]){
    int i = 0;
    int j = 0;
    PilaAR *pilaAux = crearPilaAR();

    while(infix[i] != '\0'){
        if(esOperando(infix[i]) == 1){
            postfix[j] = infix[i];
            j++;
        }else{
            if(precedencia(infix[i]) == 0){
                NodoArbol *nodoAux = crearNodo(infix[i]);
                pushPilaAR(pilaAux, nodoAux);   
            }else if(infix[i] == ')'){
                NodoArbol *comparador = peekPilaAR(pilaAux);
                while(comparador != NULL && comparador->dato != '('){
                    NodoArbol *nodoAux = popPilaAR(pilaAux);
                    postfix[j++] = nodoAux->dato;
                    free(nodoAux);
                    comparador = peekPilaAR(pilaAux);
                }
                NodoArbol *nodoBorrar = popPilaAR(pilaAux);
                free(nodoBorrar);
            }else{
                while(pilaAux->cantidad != 0 && precedencia(peekPilaAR(pilaAux)->dato) >= precedencia(infix[i])){
                    NodoArbol *nodoAux = popPilaAR(pilaAux);
                    postfix[j++] = nodoAux->dato;
                    free(nodoAux);
                }
                NodoArbol *nodoAux2 = crearNodo(infix[i]);
                pushPilaAR(pilaAux, nodoAux2);
            }
        }
        i++;
    }

    while(pilaAux->cantidad != 0){
        NodoArbol *nodoAux = popPilaAR(pilaAux);
        postfix[j++] = nodoAux->dato;
        free(nodoAux);
    }

    postfix[j] = '\0';
    free(pilaAux);
}

NodoArbol *postfix_a_arbol(char postfix[]){
    int i = 0;
    PilaAR *pila = crearPilaAR();

    while(postfix[i] != '\0'){
        if(esOperando(postfix[i]) == 1){
            NodoArbol *nodoInsertar = crearNodo(postfix[i]);
            pushPilaAR(pila, nodoInsertar);
        }else if(esOperador(postfix[i]) == 1){
            if(pila->cantidad < 2){
                printf("\nError: operador sin suficientes operandos.\n");
                liberarPilaAR(pila);
                return NULL;
            }
            NodoArbol *nodoInsertar = crearNodo(postfix[i]);
            nodoInsertar->derecha = popPilaAR(pila);
            nodoInsertar->izquierda = popPilaAR(pila);
            pushPilaAR(pila, nodoInsertar);
        }    
        i++;
    }

    NodoArbol *raizArbol = popPilaAR(pila);
    free(pila);
    return raizArbol;
}

int esOperador(char c){
    if(c == '+' || c == '-' || c == '*' || c == '/' || c == '^'){ return 1; }
    else{ return 0; }
}

int precedencia(char operador){
    if(operador == '^'){ return 3; }
    else if(operador == '*' || operador == '/'){ return 2; }
    else if(operador == '+' || operador == '-'){ return 1; }
    else if(operador == '('){ return 0; }
    return -1;
}

int esOperando(char c){
    if(c >= 97 && c <= 122){
        return 1;
    }else if(c >= 65 && c <= 90){
        return 1;
    }else if(c >= 48 && c <= 57){
        return 1;
    }else{
        return 0;
    }
}
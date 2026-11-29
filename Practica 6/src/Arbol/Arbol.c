// Hernandez Espinosa Jose Jeronimo
// 2212321

#include "Arbol.h"
#include "Pila.h"
#include "Infix.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

ArbolExpresion *crearArbolExpresion(){
    ArbolExpresion *arbol = (ArbolExpresion *)malloc(sizeof(ArbolExpresion));
    if(!arbol){ printf("\nError: no se pudo crear Arbol <crearArbolExpresion>"); return NULL; }

    arbol->raiz = NULL;
    arbol->cantidad = 0;
    return arbol;
}
void imprimirArbol_Pre_Orden(NodoArbol *nodoaraux, int nivel, char tipo){
    if(nodoaraux == NULL){ return; }
    if(tipo == 'r'){
        printf("%c Raiz\n", nodoaraux->dato);
    }else{
        for(int i = 1; i < nivel; i++){
            printf("|   ");
        }
        printf("|___%c %c\n", tipo, nodoaraux->dato);
    }    
    imprimirArbol_Pre_Orden(nodoaraux->izquierda, nivel + 1, 'I');
    imprimirArbol_Pre_Orden(nodoaraux->derecha, nivel + 1, 'D');
}
void imprimirExpresionInOrden(NodoArbol *raiz){
    if(raiz == NULL){ return; }
    if(esOperador(raiz->dato) == 1){ printf("("); }
    imprimirExpresionInOrden(raiz->izquierda);
    printf("%c", raiz->dato);
    imprimirExpresionInOrden(raiz->derecha);
    if(esOperador(raiz->dato) == 1){ printf(")"); }
}
void imprimirExpresionPreOrden(NodoArbol *raiz){
    if(raiz == NULL){ return; }
    printf("%c ", raiz->dato);
    imprimirExpresionPreOrden(raiz->izquierda);
    imprimirExpresionPreOrden(raiz->derecha);
}
void imprimirExpresionPostOrden(NodoArbol *raiz){
    if(raiz == NULL){ return; }
    imprimirExpresionPostOrden(raiz->izquierda);
    imprimirExpresionPostOrden(raiz->derecha);
    printf("%c ", raiz->dato);
}
double evaluarArbol(NodoArbol *raiz, double valores[], int asignado[], int *errorDivision){
    if(raiz == NULL){ return 0.0; }
    if(esOperando(raiz->dato) == 1){
        if(raiz->dato >= '0' && raiz->dato <= '9'){
            raiz->evaluar = (double)(raiz->dato - '0');
            return raiz->evaluar;
        }
        unsigned char idx = (unsigned char)raiz->dato;
        if(asignado[idx] == 0){
            printf("Ingresa el valor para la variable '%c': ", raiz->dato);
            scanf("%lf", &valores[idx]);
            asignado[idx] = 1;
        }
        raiz->evaluar = valores[idx];
        return raiz->evaluar;
    }

    double izq = evaluarArbol(raiz->izquierda, valores, asignado, errorDivision);
    double der = evaluarArbol(raiz->derecha, valores, asignado, errorDivision);

    if(*errorDivision == 1){ return 0.0; }

    if(raiz->dato == '+'){
        raiz->evaluar = izq + der;
    }else if(raiz->dato == '-'){
        raiz->evaluar = izq - der;
    }else if(raiz->dato == '*'){
        raiz->evaluar = izq * der;
    }else if(raiz->dato == '/'){
        if(der == 0.0){
            printf("\nError: Division entre cero detectada\n");
            *errorDivision = 1;
            return 0.0;
        }
        raiz->evaluar = izq / der;
    }else if(raiz->dato == '^'){
        raiz->evaluar = pow(izq, der);
    }
    return raiz->evaluar;
}
void liberarArbolExpresion(ArbolExpresion *arbol){
    if(!arbol){ return; }
    if(arbol->raiz != NULL){
        PilaAR *pila = crearPilaAR();
        NodoArbol *actual = arbol->raiz;
        NodoArbol *ultimov = NULL;

        while(actual != NULL || pila->cantidad > 0){
            if(actual != NULL){
                pushPilaAR(pila, actual);
                actual = actual->izquierda;
            }else{
                NodoArbol *padre = peekPilaAR(pila);
                if(padre->derecha != NULL && ultimov != padre->derecha){
                    actual = padre->derecha;
                }else{    
                    ultimov = popPilaAR(pila);
                    free(ultimov);
                }
            }
        }
        free(pila);
    }
    arbol->raiz = NULL;
    arbol->cantidad = 0;
}
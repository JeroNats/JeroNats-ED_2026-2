// Hernandez Espinosa Jose Jeronimo
// 2212321

#ifndef ARBOL_H
#define ARBOL_H

#include "Nodo.h"

typedef struct{
    NodoArbol *raiz;
    int cantidad;
}ArbolExpresion;

ArbolExpresion *crearArbolExpresion();
void imprimirArbol_Pre_Orden(NodoArbol *nodoaraux, int nivel, char tipo);
void imprimirExpresionInOrden(NodoArbol *raiz);
void imprimirExpresionPreOrden(NodoArbol *raiz);
void imprimirExpresionPostOrden(NodoArbol *raiz);
double evaluarArbol(NodoArbol *raiz, double valores[], int asignado[], int *errorDivision);
void liberarArbolExpresion(ArbolExpresion *arbol);

#endif
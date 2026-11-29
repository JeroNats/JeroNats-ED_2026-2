// Hernandez Espinosa Jose Jeronimo
// 2212321

#ifndef PILA_H
#define PILA_H

#include "Nodo.h"
#include <stdlib.h>

// Pilas Normales
typedef struct{
    Nodo *cima;
    size_t cant;
}Pila;

// Pilas para Arboles
typedef struct NodoPilaAR{
    NodoArbol *nodoar;
    struct NodoPilaAR *siguiente;
    size_t cant;
}NodoPilaAR;

typedef struct{
    NodoPilaAR *cima;
    int cantidad;
    size_t cant;
}PilaAR;

// Funciones Pilas normales
Pila *crearPila();
void pushPila(Pila *pila, Nodo *nodoAInsertar);
Nodo *popPila(Pila *pila);
void *peekPila(Pila *pila);
void liberarPila(Pila *pila);

// Funciones Pilas para Arbol
PilaAR *crearPilaAR();
void pushPilaAR(PilaAR *pilaar, NodoArbol *nodoar);
NodoArbol *popPilaAR(PilaAR *pilaar);
NodoArbol *peekPilaAR(PilaAR *pilaar);
void liberarPilaAR(PilaAR *pilaar);

#endif
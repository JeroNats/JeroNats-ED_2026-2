// Hernandez Espinosa Jose Jeronimo
// 2212321

#include "Pila.h"
#include <stdlib.h>
#include <stdio.h>

Pila *crearPila(){
    Pila *newPila = (Pila *)malloc(sizeof(Pila));
    if(!newPila){ printf("\nError al crear la nueva pila\n"); return NULL; }

    newPila->cima = NULL;
    newPila->cant = 0;

    return newPila;
}
void pushPila(Pila *pila, Nodo *nodoAInsertar){
    if(!pila){ printf("\nError: la Pila es invalida\n"); return; }
    if(!nodoAInsertar){ printf("\nError: el Nodo a insertar no es valido\n"); return; }

    nodoAInsertar->sig = pila->cima;
    pila->cima = nodoAInsertar;
    pila->cant++;
}
Nodo *popPila(Pila *pila){
    if(!pila){ printf("\nError: la pila es invalida"); return NULL; }
    if(pila->cima == NULL){ return NULL; }
 
    Nodo *nodoAExtraer = pila->cima;
    pila->cima = pila->cima->sig;
    pila->cant--;

    return nodoAExtraer;
}
void *peekPila(Pila *pila){
    if(!pila){ printf("\nError: la pila es invalida"); return NULL; }
    if(pila->cima == NULL){ return NULL; }

    return pila->cima->dato;
}
void liberarPila(Pila *pila){
    if(!pila){ printf("\nError: la pila es invalida"); return; }
    while(pila->cima != NULL){
        Nodo *aux = popPila(pila);
        free(aux);
    }
    free(pila);
}

// Funciones para Arbol
PilaAR *crearPilaAR(){
    PilaAR *pilaar = (PilaAR *)malloc(sizeof(PilaAR));
    if(!pilaar){ printf("\nError: no se pudo crear la Pila tipo Arbol <crearPilaAR>"); return NULL; }

    pilaar->cima = NULL;
    pilaar->cantidad = 0;
    pilaar->cant = 0;

    return pilaar;
}

void pushPilaAR(PilaAR *pilaar, NodoArbol *nodoar){
    if(!pilaar){ printf("\nError: La Pila tipo Arbol es invalida <pushPilaAR>"); return; }
    if(!nodoar){ printf("\nError: El Nodo tipo Arbol que se quiso pushear es invalido <pushPilaAR>"); return; }

    NodoPilaAR *nodopilaar = (NodoPilaAR *)malloc(sizeof(NodoPilaAR));
    if(!nodopilaar){ printf("\nError: sin memoria en <pushPilaAR>"); return; }

    nodopilaar->nodoar = nodoar;
    nodopilaar->siguiente = pilaar->cima;

    pilaar->cima = nodopilaar;
    pilaar->cantidad++;
}
NodoArbol *popPilaAR(PilaAR *pilaar){
    if(!pilaar){ printf("\nError: La Pila tipo Arbol es invalida <popPilaAR>"); return NULL; }
    if(pilaar->cima == NULL){ return NULL; }

    NodoPilaAR *auxPAR = pilaar->cima;
    NodoArbol *auxNAR = auxPAR->nodoar;

    pilaar->cima = pilaar->cima->siguiente;
    free(auxPAR);
    pilaar->cantidad--;

    return auxNAR;
}
NodoArbol *peekPilaAR(PilaAR *pilaar){
    if(!pilaar){ printf("\nError: La Pila tipo Arbol es invalida <peekPilaAR>"); return NULL; }
    if(pilaar->cima == NULL){ return NULL; }

    return pilaar->cima->nodoar;
}
void liberarPilaAR(PilaAR *pilaar){
    if(!pilaar){ return; }
    while(pilaar->cima != NULL){
        NodoArbol *aux = popPilaAR(pilaar);
        free(aux);
    }
    free(pilaar);
}
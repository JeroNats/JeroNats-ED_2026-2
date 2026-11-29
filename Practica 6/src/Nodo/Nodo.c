// Hernandez Espinosa Jose Jeronimo
// 2212321

#include "Nodo.h"
#include <stdlib.h>
#include <stdio.h>

NodoArbol *crearNodo(char c){
    NodoArbol *nodoArbol = (NodoArbol *)malloc(sizeof(NodoArbol));
    if(!nodoArbol){ printf("\nError al crear el nuevo Nodo Arbol\n"); return NULL; }

    nodoArbol->dato = c;
    nodoArbol->evaluar = 0.0;
    nodoArbol->izquierda = NULL;
    nodoArbol->derecha = NULL;
    return nodoArbol;
}
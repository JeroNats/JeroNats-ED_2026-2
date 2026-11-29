// Hernandez Espinosa Jose Jeronimo
// 2212321

#include "Arbol.h"
#include <stdlib.h>
#include <stdio.h>

NodoArbol *crearNodoArbol(void *dato){
    NodoArbol *nodo = (NodoArbol *)malloc(sizeof(NodoArbol));
    if(!nodo){
        printf("\nError: no se pudo crear NodoArbol <crearNodoArbol>");
        return NULL;
    }
    nodo->dato = dato;
    nodo->izquierda = NULL;
    nodo->derecha = NULL;
    return nodo;
}
Arbol *crearArbol(fn_comparar comparar, fn_imprimir imprimir){
    Arbol *arbol = (Arbol *)malloc(sizeof(Arbol));
    if(!arbol){
        printf("\nError: no se pudo crear Arbol <crearArbol>");
        return NULL;
    }
    arbol->raiz = NULL;
    arbol->cantidad = 0;
    arbol->comparar = comparar;
    arbol->imprimir = imprimir;
    return arbol;
}
void insertarArbolOrdenado(Arbol *arbol, void *dato){
    if(!arbol || !dato){ return; }

    NodoArbol *nuevo = crearNodoArbol(dato);
    if(!nuevo){ return; }

    if(arbol->raiz == NULL){
        arbol->raiz = nuevo;
        arbol->cantidad++;
        return;
    }

    NodoArbol *act = arbol->raiz;
    NodoArbol *padre = NULL;

    while(act != NULL){
        padre = act;
        if(arbol->comparar(dato, act->dato) <= 0){
            act = act->izquierda;
        }else{
            act = act->derecha;
        }
    }

    if(arbol->comparar(dato, padre->dato) <= 0){
        padre->izquierda = nuevo;
    }else{
        padre->derecha = nuevo;
    }
    arbol->cantidad++;
}
static void recorrerInOrden(NodoArbol *nodo, fn_imprimir imprimir){
    if(nodo == NULL){ return; }
    recorrerInOrden(nodo->izquierda, imprimir);
    imprimir(nodo->dato);
    recorrerInOrden(nodo->derecha, imprimir);
}
void imprimirArbolInOrden(Arbol *arbol){
    if(!arbol || arbol->raiz == NULL){ return; }
    recorrerInOrden(arbol->raiz, arbol->imprimir);
}
static void liberarNodos(NodoArbol *nodo){
    if(nodo == NULL){ return; }
    liberarNodos(nodo->izquierda);
    liberarNodos(nodo->derecha);
    free(nodo);
}
void liberarArbol(Arbol *arbol){
    if(!arbol){ return; }
    liberarNodos(arbol->raiz);
    arbol->raiz = NULL;
    arbol->cantidad = 0;
    free(arbol);
}
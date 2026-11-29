// Hernandez Espinosa Jose Jeronimo
// 2212321

#ifndef NODO_H
#define NODO_H

typedef struct Nodo{ 
    struct Nodo *padre;
    struct Nodo *izquierda;
    struct Nodo *derecha;
    struct Nodo *sig;
    void *dato;
}Nodo;

typedef struct NodoArbol{
    char dato; 
    double evaluar;
    struct NodoArbol *izquierda;
    struct NodoArbol *derecha;
}NodoArbol; 

NodoArbol *crearNodo(char c);

#endif
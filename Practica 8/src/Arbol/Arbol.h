// Hernandez Espinosa Jose Jeronimo
// 2212321

#ifndef ARBOL_H
#define ARBOL_H

typedef int (*fn_comparar)(void *, void *);
typedef void (*fn_imprimir)(void *);

typedef struct NodoArbol{
    void *dato;
    struct NodoArbol *izquierda;
    struct NodoArbol *derecha;
}NodoArbol;

typedef struct{
    NodoArbol *raiz;
    int cantidad;
    fn_comparar comparar;
    fn_imprimir imprimir;
}Arbol;

NodoArbol *crearNodoArbol(void *dato);
Arbol *crearArbol(fn_comparar comparar, fn_imprimir imprimir);
void insertarArbolOrdenado(Arbol *arbol, void *dato);
void imprimirArbolInOrden(Arbol *arbol);
void liberarArbol(Arbol *arbol);

#endif
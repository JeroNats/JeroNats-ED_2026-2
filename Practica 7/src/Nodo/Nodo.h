// Hernandez Espinosa Jose Jeronimo
// 2212321

#ifndef NODO_H
#define NODO_H

typedef struct{
    char nombre[64];
    int paginas;
}Archivo;

typedef struct NodoArbol{
    Archivo *archivo;
    struct NodoArbol *izquierda;
    struct NodoArbol *derecha;
}NodoArbol;

Archivo *crearArchivoAleatorio();
NodoArbol *crearNodoArbol(Archivo *archivo);

#endif
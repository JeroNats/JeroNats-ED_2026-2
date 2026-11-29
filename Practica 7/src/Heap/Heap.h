// Hernandez Espinosa Jose Jeronimo
// 2212321

#ifndef HEAP_H
#define HEAP_H

#include "Nodo.h"

typedef struct{
    Archivo **datos;
    int cantidad;
    int capacidad;
    int esMinHeap; // 1 = Min-Heap (por defecto), 0 = Max-Heap
    NodoArbol *raiz;
}HeapImpresion;

HeapImpresion *crearHeap(int capacidadInicial);
int tieneMayorPrioridad(HeapImpresion *heap, Archivo *a, Archivo *b);
void heapifyHundir(HeapImpresion *heap, int i);
void heapifyFlotar(HeapImpresion *heap, int i);
void construirHeap(HeapImpresion *heap);

void cambiarPrioridad(HeapImpresion *heap);
void insertarArchivo(HeapImpresion *heap, Archivo *archivo);
Archivo *procesarArchivo(HeapImpresion *heap);
int eliminarArchivoIndice(HeapImpresion *heap, int indice);
void vaciarHeap(HeapImpresion *heap);
void liberarHeap(HeapImpresion *heap);

void sincronizarArbol(HeapImpresion *heap);
void imprimirTop5Heap(HeapImpresion *heap);
void imprimirArregloHeap(HeapImpresion *heap);
void imprimirArbol_Pre_Orden(NodoArbol *nodoaraux, int nivel, char tipo);

#endif
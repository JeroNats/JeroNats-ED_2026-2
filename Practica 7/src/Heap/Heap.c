// Hernandez Espinosa Jose Jeronimo
// 2212321

#include "Heap.h"
#include <stdlib.h>
#include <stdio.h>

static void liberarNodosArbol(NodoArbol *raiz){
    if(raiz == NULL){ return; }
    liberarNodosArbol(raiz->izquierda);
    liberarNodosArbol(raiz->derecha);
    free(raiz);
}

static NodoArbol *construirArbolDesdeArreglo(Archivo **datos, int cantidad, int i){
    if(i >= cantidad){ return NULL; }

    NodoArbol *nodo = crearNodoArbol(datos[i]);
    if(!nodo){ return NULL; }

    nodo->izquierda = construirArbolDesdeArreglo(datos, cantidad, (2 * i) + 1);
    nodo->derecha = construirArbolDesdeArreglo(datos, cantidad, (2 * i) + 2);
    return nodo;
}

void sincronizarArbol(HeapImpresion *heap){
    if(!heap){ return; }
    liberarNodosArbol(heap->raiz);
    heap->raiz = construirArbolDesdeArreglo(heap->datos, heap->cantidad, 0);
}

HeapImpresion *crearHeap(int capacidadInicial){
    HeapImpresion *heap = (HeapImpresion *)malloc(sizeof(HeapImpresion));
    if(!heap){
        printf("\nError: no se pudo crear Heap <crearHeap>");
        return NULL;
    }

    heap->datos = (Archivo **)malloc(sizeof(Archivo *) * capacidadInicial);
    if(!heap->datos){
        printf("\nError: no se pudo reservar arreglo del Heap <crearHeap>");
        free(heap);
        return NULL;
    }

    heap->cantidad = 0;
    heap->capacidad = capacidadInicial;
    heap->esMinHeap = 1; // Por defecto: menor cantidad de paginas primero
    heap->raiz = NULL;
    return heap;
}

int tieneMayorPrioridad(HeapImpresion *heap, Archivo *a, Archivo *b){
    if(heap->esMinHeap == 1){
        return a->paginas < b->paginas;
    }else{
        return a->paginas > b->paginas;
    }
}

void heapifyHundir(HeapImpresion *heap, int i){
    int prioritario = i;
    int izq = (2 * i) + 1;
    int der = (2 * i) + 2;

    if(izq < heap->cantidad && tieneMayorPrioridad(heap, heap->datos[izq], heap->datos[prioritario])){
        prioritario = izq;
    }
    if(der < heap->cantidad && tieneMayorPrioridad(heap, heap->datos[der], heap->datos[prioritario])){
        prioritario = der;
    }

    if(prioritario != i){
        Archivo *aux = heap->datos[i];
        heap->datos[i] = heap->datos[prioritario];
        heap->datos[prioritario] = aux;

        heapifyHundir(heap, prioritario);
    }
}

void heapifyFlotar(HeapImpresion *heap, int i){
    while(i > 0){
        int padre = (i - 1) / 2;
        if(tieneMayorPrioridad(heap, heap->datos[i], heap->datos[padre])){
            Archivo *aux = heap->datos[i];
            heap->datos[i] = heap->datos[padre];
            heap->datos[padre] = aux;
            i = padre;
        }else{
            break;
        }
    }
}

void construirHeap(HeapImpresion *heap){
    if(!heap || heap->cantidad <= 1){
        sincronizarArbol(heap);
        return;
    }
    for(int i = (heap->cantidad / 2) - 1; i >= 0; i--){
        heapifyHundir(heap, i);
    }
    sincronizarArbol(heap);
}

void cambiarPrioridad(HeapImpresion *heap){
    if(!heap){ return; }
    heap->esMinHeap = (heap->esMinHeap == 1) ? 0 : 1;
    construirHeap(heap);
}

void insertarArchivo(HeapImpresion *heap, Archivo *archivo){
    if(!heap || !archivo){ return; }

    if(heap->cantidad == heap->capacidad){
        int nuevaCapacidad = heap->capacidad * 2;
        Archivo **temp = (Archivo **)realloc(heap->datos, sizeof(Archivo *) * nuevaCapacidad);
        if(!temp){
            printf("\nError: sin memoria al expandir el Heap <insertarArchivo>");
            return;
        }
        heap->datos = temp;
        heap->capacidad = nuevaCapacidad;
    }

    int idx = heap->cantidad;
    heap->datos[idx] = archivo;
    heap->cantidad++;

    heapifyFlotar(heap, idx);
    sincronizarArbol(heap);
}

Archivo *procesarArchivo(HeapImpresion *heap){
    if(!heap || heap->cantidad == 0){ return NULL; }

    Archivo *atendido = heap->datos[0];
    heap->cantidad--;

    if(heap->cantidad > 0){
        heap->datos[0] = heap->datos[heap->cantidad];
        heapifyHundir(heap, 0);
    }

    sincronizarArbol(heap);
    return atendido;
}

int eliminarArchivoIndice(HeapImpresion *heap, int indice){
    if(!heap || indice < 0 || indice >= heap->cantidad){ return 0; }

    free(heap->datos[indice]);
    heap->cantidad--;

    if(indice < heap->cantidad){
        heap->datos[indice] = heap->datos[heap->cantidad];
        heapifyFlotar(heap, indice);
        heapifyHundir(heap, indice);
    }

    sincronizarArbol(heap);
    return 1;
}

void vaciarHeap(HeapImpresion *heap){
    if(!heap){ return; }
    for(int i = 0; i < heap->cantidad; i++){
        free(heap->datos[i]);
        heap->datos[i] = NULL;
    }
    heap->cantidad = 0;
    liberarNodosArbol(heap->raiz);
    heap->raiz = NULL;
}

void liberarHeap(HeapImpresion *heap){
    if(!heap){ return; }
    vaciarHeap(heap);
    free(heap->datos);
    free(heap);
}

void imprimirTop5Heap(HeapImpresion *heap){
    printf("\n------------------------------------------------------");
    if(heap->esMinHeap == 1){
        printf("\n PRIORIDAD ACTUAL: MIN-HEAP (Menor paginas primero)");
    }else{
        printf("\n PRIORIDAD ACTUAL: MAX-HEAP (Mayor paginas primero)");
    }
    printf("\n PRIMEROS 5 ARCHIVOS EN EL HEAP (Total: %d):", heap->cantidad);
    printf("\n------------------------------------------------------");

    if(heap->cantidad == 0){
        printf("\n   [ Cola de impresion vacia ]");
    }else{
        int limite = (heap->cantidad < 5) ? heap->cantidad : 5;
        for(int i = 0; i < limite; i++){
            printf("\n   [%d] %-18s | %3d paginas", i, heap->datos[i]->nombre, heap->datos[i]->paginas);
        }
    }
    printf("\n------------------------------------------------------");
}

void imprimirArregloHeap(HeapImpresion *heap){
    printf("\n--- Version Arreglo ---\n");
    if(heap->cantidad == 0){
        printf("[ Vacio ]\n");
        return;
    }
    for(int i = 0; i < heap->cantidad; i++){
        printf("[%d] %s (%d pags)\n", i, heap->datos[i]->nombre, heap->datos[i]->paginas);
    }
}

void imprimirArbol_Pre_Orden(NodoArbol *nodoaraux, int nivel, char tipo){
    if(nodoaraux == NULL){ return; }
    if(tipo == 'r'){
        printf("%s (%d pags) [Raiz]\n", nodoaraux->archivo->nombre, nodoaraux->archivo->paginas);
    }else{
        for(int i = 1; i < nivel; i++){
            printf("|   ");
        }
        printf("|___%c %s (%d pags)\n", tipo, nodoaraux->archivo->nombre, nodoaraux->archivo->paginas);
    }
    imprimirArbol_Pre_Orden(nodoaraux->izquierda, nivel + 1, 'I');
    imprimirArbol_Pre_Orden(nodoaraux->derecha, nivel + 1, 'D');
}
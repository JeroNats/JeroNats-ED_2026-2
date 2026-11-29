// Hernandez Espinosa Jose Jeronimo
// 2212321

#include "Nodo.h"
#include <stdlib.h>
#include <stdio.h>

Archivo *crearArchivoAleatorio(){
    Archivo *nuevo = (Archivo *)malloc(sizeof(Archivo));
    if(!nuevo){
        printf("\nError: no se pudo crear Archivo <crearArchivoAleatorio>");
        return NULL;
    }

    const char *prefijos[] = {
        "Reporte", "Tesis", "Practica", "Factura", "Contrato",
        "Manual", "Proyecto", "Resumen", "Examen", "Apuntes"
    };
    const char *extensiones[] = {
        ".pdf", ".docx", ".txt", ".pptx", ".c"
    };

    int idxPref = rand() % 10;
    int idxExt = rand() % 5;
    int numDoc = (rand() % 99) + 1;

    snprintf(nuevo->nombre, sizeof(nuevo->nombre), "%s_%02d%s", prefijos[idxPref], numDoc, extensiones[idxExt]);
    nuevo->paginas = (rand() % 100) + 1;

    return nuevo;
}

NodoArbol *crearNodoArbol(Archivo *archivo){
    NodoArbol *nodo = (NodoArbol *)malloc(sizeof(NodoArbol));
    if(!nodo){
        printf("\nError: no se pudo crear NodoArbol <crearNodoArbol>");
        return NULL;
    }

    nodo->archivo = archivo;
    nodo->izquierda = NULL;
    nodo->derecha = NULL;
    return nodo;
}
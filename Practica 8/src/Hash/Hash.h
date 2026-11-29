// Hernandez Espinosa Jose Jeronimo
// 2212321

#ifndef HASH_H
#define HASH_H

#include <stddef.h>
#include "Arbol.h"

typedef int (*fn_folding)(void *);

typedef struct{
    char nombre[32];
    void **table;
    size_t size;
    size_t count;
    fn_folding folding;
    fn_comparar comparar;
}HashQTable;

HashQTable *crearHashQTable(const char *nombre, size_t tamInicial, fn_folding folding, fn_comparar comparar);
int insertarHash(HashQTable *ht, void *dato);
void *buscarUnoHash(HashQTable *ht, void *clave);
void buscarTodosHash(HashQTable *ht, void *clave, Arbol *resultados);
int eliminarPunteroHash(HashQTable *ht, void *clave, void *punteroExacto);
void remapHash(HashQTable *ht, size_t nuevoTam);
void liberarHashQTable(HashQTable *ht);

int foldingISBN(void *dato);
int foldingTitulo(void *dato);
int foldingInicialTitulo(void *dato);
int foldingAutor(void *dato);
int foldingInicialAutor(void *dato);
int foldingFecha(void *dato);

int compararISBN(void *a, void *b);
int compararTituloExacto(void *a, void *b);
int compararInicialTitulo(void *a, void *b);
int compararAutorExacto(void *a, void *b);
int compararInicialAutor(void *a, void *b);
int compararFecha(void *a, void *b);

#endif
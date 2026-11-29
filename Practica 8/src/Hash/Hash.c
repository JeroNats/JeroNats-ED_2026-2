// Hernandez Espinosa Jose Jeronimo
// 2212321

#include "Hash.h"
#include "Libro.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

static int esPrimo(size_t n){
    if(n <= 1){ return 0; }
    if(n <= 3){ return 1; }
    if(n % 2 == 0 || n % 3 == 0){ return 0; }
    for(size_t i = 5; i * i <= n; i += 6){
        if(n % i == 0 || n % (i + 2) == 0){ return 0; }
    }
    return 1;
}

static size_t siguientePrimo(size_t n){
    if(n < 7){ return 7; }
    while(!esPrimo(n)){
        n++;
    }
    return n;
}

static void verificarFactorCarga(HashQTable *ht){
    if(!ht || ht->size == 0){ return; }
    double factor = (double)ht->count / (double)ht->size;

    if(factor > 0.60 || (ht->count > 0 && factor < 0.30 && ht->size > 7)){
        size_t estimado = (size_t)ceil((double)ht->count / 0.45);
        size_t nuevoTam = siguientePrimo(estimado);
        if(factor > 0.60 && nuevoTam <= ht->size){
            nuevoTam = siguientePrimo(ht->size + 1);
        }
        if(nuevoTam != ht->size){
            printf("  [Remap %s] Factor %.1f%% fuera de [30%%-60%%]: %zu -> %zu casillas\n",
                   ht->nombre, factor * 100.0, ht->size, nuevoTam);
            remapHash(ht, nuevoTam);
        }
    }
}

HashQTable *crearHashQTable(const char *nombre, size_t tamInicial, fn_folding folding, fn_comparar comparar){
    HashQTable *ht = (HashQTable *)malloc(sizeof(HashQTable));
    if(!ht){
        printf("\nError: no se pudo crear HashQTable <crearHashQTable>");
        return NULL;
    }

    size_t tamPrimo = siguientePrimo(tamInicial);
    ht->table = (void **)calloc(tamPrimo, sizeof(void *));
    if(!ht->table){
        printf("\nError: no se pudo reservar arreglo Hash <crearHashQTable>");
        free(ht);
        return NULL;
    }

    strncpy(ht->nombre, nombre, sizeof(ht->nombre) - 1);
    ht->nombre[sizeof(ht->nombre) - 1] = '\0';
    ht->size = tamPrimo;
    ht->count = 0;
    ht->folding = folding;
    ht->comparar = comparar;
    return ht;
}

void remapHash(HashQTable *ht, size_t nuevoTam){
    if(!ht || nuevoTam == 0){ return; }

    void **viejaTabla = ht->table;
    size_t viejoTam = ht->size;

    void **nuevaTabla = (void **)calloc(nuevoTam, sizeof(void *));
    if(!nuevaTabla){
        printf("\nError: sin memoria en <remapHash>");
        return;
    }

    ht->table = nuevaTabla;
    ht->size = nuevoTam;
    ht->count = 0;

    for(size_t i = 0; i < viejoTam; i++){
        if(viejaTabla[i] != NULL && viejaTabla[i] != (void *)ht){
            void *dato = viejaTabla[i];
            size_t base = (size_t)abs(ht->folding(dato)) % ht->size;
            for(size_t k = 0; k < ht->size; k++){
                size_t pos = (base + k * k) % ht->size;
                if(ht->table[pos] == NULL){
                    ht->table[pos] = dato;
                    ht->count++;
                    break;
                }
            }
        }
    }

    free(viejaTabla);
}

int insertarHash(HashQTable *ht, void *dato){
    if(!ht || !dato){ return 0; }

    size_t base = (size_t)abs(ht->folding(dato)) % ht->size;
    for(size_t k = 0; k < ht->size; k++){
        size_t pos = (base + k * k) % ht->size;
        if(ht->table[pos] == NULL || ht->table[pos] == (void *)ht){
            ht->table[pos] = dato;
            ht->count++;
            verificarFactorCarga(ht);
            return 1;
        }
    }

    remapHash(ht, siguientePrimo(ht->size * 2));
    return insertarHash(ht, dato);
}

void *buscarUnoHash(HashQTable *ht, void *clave){
    if(!ht || !clave){ return NULL; }

    size_t base = (size_t)abs(ht->folding(clave)) % ht->size;
    for(size_t k = 0; k < ht->size; k++){
        size_t pos = (base + k * k) % ht->size;
        if(ht->table[pos] == NULL){
            return NULL;
        }
        if(ht->table[pos] != (void *)ht && ht->comparar(ht->table[pos], clave) == 0){
            return ht->table[pos];
        }
    }
    return NULL;
}

void buscarTodosHash(HashQTable *ht, void *clave, Arbol *resultados){
    if(!ht || !clave || !resultados){ return; }

    size_t base = (size_t)abs(ht->folding(clave)) % ht->size;
    for(size_t k = 0; k < ht->size; k++){
        size_t pos = (base + k * k) % ht->size;
        if(ht->table[pos] == NULL){
            break;
        }
        if(ht->table[pos] != (void *)ht && ht->comparar(ht->table[pos], clave) == 0){
            insertarArbolOrdenado(resultados, ht->table[pos]);
        }
    }
}

int eliminarPunteroHash(HashQTable *ht, void *clave, void *punteroExacto){
    if(!ht || !clave || !punteroExacto){ return 0; }

    size_t base = (size_t)abs(ht->folding(clave)) % ht->size;
    for(size_t k = 0; k < ht->size; k++){
        size_t pos = (base + k * k) % ht->size;
        if(ht->table[pos] == NULL){
            return 0;
        }
        if(ht->table[pos] == punteroExacto){
            ht->table[pos] = (void *)ht;
            ht->count--;
            verificarFactorCarga(ht);
            return 1;
        }
    }
    return 0;
}

void liberarHashQTable(HashQTable *ht){
    if(!ht){ return; }
    free(ht->table);
    free(ht);
}

int foldingISBN(void *dato){
    Libro *libro = (Libro *)dato;
    int clave = 0, segmento = 0, peso = 1, cont = 0;

    for(int i = 0; libro->isbn[i] != '\0'; i++){
        if(libro->isbn[i] == '-'){ continue; }
        if(cont != 0 && cont % 3 == 0){
            clave += segmento * peso;
            segmento = 0;
            peso++;
        }
        segmento += toupper((unsigned char)libro->isbn[i]);
        cont++;
    }
    clave += segmento * peso;
    return clave;
}

int foldingTitulo(void *dato){
    Libro *libro = (Libro *)dato;
    int clave = 0, segmento = 0, peso = 1;

    for(int i = 0; libro->titulo[i] != '\0'; i++){
        if(i != 0 && i % 3 == 0){
            clave += segmento * peso;
            segmento = 0;
            peso++;
        }
        segmento += toupper((unsigned char)libro->titulo[i]);
    }
    clave += segmento * peso;
    return clave;
}

int foldingInicialTitulo(void *dato){
    Libro *libro = (Libro *)dato;
    return toupper((unsigned char)libro->titulo[0]);
}

int foldingAutor(void *dato){
    Libro *libro = (Libro *)dato;
    int clave = 0, segmento = 0, peso = 1;

    for(int i = 0; libro->autor[i] != '\0'; i++){
        if(i != 0 && i % 2 == 0){
            clave += segmento * peso;
            segmento = 0;
            peso++;
        }
        segmento += toupper((unsigned char)libro->autor[i]);
    }
    clave += segmento * peso;
    return clave;
}

int foldingInicialAutor(void *dato){
    Libro *libro = (Libro *)dato;
    return toupper((unsigned char)libro->autor[0]);
}

int foldingFecha(void *dato){
    Libro *libro = (Libro *)dato;
    int fecha = abs(libro->fecha);
    return (fecha / 100) + ((fecha % 100) * 7);
}

int compararISBN(void *a, void *b){
    Libro *la = (Libro *)a;
    Libro *lb = (Libro *)b;
    return compararSinMayus(la->isbn, lb->isbn);
}

int compararTituloExacto(void *a, void *b){
    Libro *la = (Libro *)a;
    Libro *lb = (Libro *)b;
    return compararSinMayus(la->titulo, lb->titulo);
}

int compararInicialTitulo(void *a, void *b){
    Libro *la = (Libro *)a;
    Libro *lb = (Libro *)b;
    return toupper((unsigned char)la->titulo[0]) - toupper((unsigned char)lb->titulo[0]);
}

int compararAutorExacto(void *a, void *b){
    Libro *la = (Libro *)a;
    Libro *lb = (Libro *)b;
    return compararSinMayus(la->autor, lb->autor);
}

int compararInicialAutor(void *a, void *b){
    Libro *la = (Libro *)a;
    Libro *lb = (Libro *)b;
    return toupper((unsigned char)la->autor[0]) - toupper((unsigned char)lb->autor[0]);
}

int compararFecha(void *a, void *b){
    Libro *la = (Libro *)a;
    Libro *lb = (Libro *)b;
    return la->fecha - lb->fecha;
}
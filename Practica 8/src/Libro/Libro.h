// Hernandez Espinosa Jose Jeronimo
// 2212321

#ifndef LIBRO_H
#define LIBRO_H

typedef struct{
    char isbn[25];
    char titulo[100];
    char autor[80];
    int fecha;
    int disponible;
}Libro;

typedef struct{
    int cantidad;
    Libro *libros;
}Acervo;

Acervo obtener_libros(void);
Libro *crearLibro(const char *isbn, const char *titulo, const char *autor, int fecha, int disponible);
void imprimirLibro(void *vlibro);
void imprimirLibroDetalle(Libro *libro);

int compararSinMayus(const char *a, const char *b);
int compararTitulo(void *a, void *b);
int compararPorTitulo(void *a, void *b);
int compararPorFechaYTitulo(void *a, void *b);
int compararPorAutorYTitulo(void *a, void *b);

#endif
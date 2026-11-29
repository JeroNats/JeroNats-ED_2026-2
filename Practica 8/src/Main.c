// Hernandez Espinosa Jose Jeronimo
// 2212321

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Libro.h"
#include "Hash.h"
#include "Arbol.h"

typedef struct{
    HashQTable *tablaISBN;
    HashQTable *tablaTitulo;
    HashQTable *tablaInicialTitulo;
    HashQTable *tablaAutor;
    HashQTable *tablaInicialAutor;
    HashQTable *tablaFecha;
}MotorBusqueda;

void limpiarBuffer(){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

void leerCadena(const char *mensaje, char *destino, int tam){
    printf("%s", mensaje);
    if(fgets(destino, tam, stdin) != NULL){
        size_t len = strlen(destino);
        while(len > 0 && (destino[len - 1] == '\n' || destino[len - 1] == '\r')){
            destino[len - 1] = '\0';
            len--;
        }
    }
}

void imprimirEncabezadoTabla(){
    printf("\n%-18s | %-41s | %-25s | %s | %s\n", "ISBN", "TITULO", "AUTOR", "ANIO", "ESTADO");
}

void insertarLibroEnMotor(MotorBusqueda *motor, Libro *libro){
    insertarHash(motor->tablaISBN, libro);
    insertarHash(motor->tablaTitulo, libro);
    insertarHash(motor->tablaInicialTitulo, libro);
    insertarHash(motor->tablaAutor, libro);
    insertarHash(motor->tablaInicialAutor, libro);
    insertarHash(motor->tablaFecha, libro);
}

int eliminarLibroPorISBN(MotorBusqueda *motor, const char *isbn){
    Libro clave;
    strncpy(clave.isbn, isbn, sizeof(clave.isbn) - 1);
    clave.isbn[sizeof(clave.isbn) - 1] = '\0';

    Libro *encontrado = (Libro *)buscarUnoHash(motor->tablaISBN, &clave);
    if(!encontrado){
        return 0;
    }

    eliminarPunteroHash(motor->tablaISBN, encontrado, encontrado);
    eliminarPunteroHash(motor->tablaTitulo, encontrado, encontrado);
    eliminarPunteroHash(motor->tablaInicialTitulo, encontrado, encontrado);
    eliminarPunteroHash(motor->tablaAutor, encontrado, encontrado);
    eliminarPunteroHash(motor->tablaInicialAutor, encontrado, encontrado);
    eliminarPunteroHash(motor->tablaFecha, encontrado, encontrado);

    free(encontrado);
    return 1;
}

void cargarAcervoInicial(MotorBusqueda *motor){
    Acervo acervo = obtener_libros();
    if(!acervo.libros){ return; }

    for(int i = 0; i < acervo.cantidad; i++){
        Libro *copia = crearLibro(
            acervo.libros[i].isbn,
            acervo.libros[i].titulo,
            acervo.libros[i].autor,
            acervo.libros[i].fecha,
            acervo.libros[i].disponible
        );
        if(copia){
            insertarLibroEnMotor(motor, copia);
        }
    }
}

void liberarMotor(MotorBusqueda *motor){
    if(!motor){ return; }

    for(size_t i = 0; i < motor->tablaISBN->size; i++){
        void *celda = motor->tablaISBN->table[i];
        if(celda != NULL && celda != (void *)motor->tablaISBN){
            free(celda);
        }
    }

    liberarHashQTable(motor->tablaISBN);
    liberarHashQTable(motor->tablaTitulo);
    liberarHashQTable(motor->tablaInicialTitulo);
    liberarHashQTable(motor->tablaAutor);
    liberarHashQTable(motor->tablaInicialAutor);
    liberarHashQTable(motor->tablaFecha);
}

void menuBuscarISBN(MotorBusqueda *motor){
    Libro clave;
    leerCadena("\nIngresa el ISBN a buscar: ", clave.isbn, sizeof(clave.isbn));

    Libro *res = (Libro *)buscarUnoHash(motor->tablaISBN, &clave);
    if(!res){
        printf("\nNo se encontro ningun libro con ISBN '%s'.\n", clave.isbn);
    }else{
        printf("\nLibro encontrado:");
        imprimirLibroDetalle(res);
    }
}

void menuBuscarTitulo(MotorBusqueda *motor){
    int sub = 0;
    printf("\nBUSQUEDA POR TITULO");
    printf("\n[1] Por titulo exacto");
    printf("\n[2] Por rango de iniciales");
    printf("\nSelecciona una opcion: ");
    if(scanf("%d", &sub) != 1){
        limpiarBuffer();
        return;
    }
    limpiarBuffer();

    if(sub == 1){
        Libro clave;
        leerCadena("\nIngresa el titulo exacto: ", clave.titulo, sizeof(clave.titulo));

        Libro *res = (Libro *)buscarUnoHash(motor->tablaTitulo, &clave);
        if(!res){
            printf("\nNo se encontro el libro '%s'.\n", clave.titulo);
        }else{
            printf("\nLibro encontrado:");
            imprimirLibroDetalle(res);
        }
    }else if(sub == 2){
        char inf, sup;
        printf("\nInicial limite inferior (A-Z): ");
        scanf(" %c", &inf);
        limpiarBuffer();
        printf("Inicial limite superior (A-Z): ");
        scanf(" %c", &sup);
        limpiarBuffer();

        inf = (char)toupper((unsigned char)inf);
        sup = (char)toupper((unsigned char)sup);
        if(inf > sup){
            char aux = inf;
            inf = sup;
            sup = aux;
        }

        Arbol *resultados = crearArbol(compararPorTitulo, imprimirLibro);
        Libro clave;
        for(char c = inf; c <= sup; c++){
            clave.titulo[0] = c;
            clave.titulo[1] = '\0';
            buscarTodosHash(motor->tablaInicialTitulo, &clave, resultados);
        }

        if(resultados->cantidad == 0){
            printf("\nNo hay libros con titulo entre '%c' y '%c'.\n", inf, sup);
        }else{
            printf("\nResultados [%c - %c] ordenados por titulo (%d):", inf, sup, resultados->cantidad);
            imprimirEncabezadoTabla();
            imprimirArbolInOrden(resultados);
        }
        liberarArbol(resultados);
    }else{
        printf("\nOpcion invalida.\n");
    }
}

void menuBuscarAutor(MotorBusqueda *motor){
    int sub = 0;
    printf("\nBUSQUEDA POR AUTOR");
    printf("\n[1] Por nombre de autor");
    printf("\n[2] Por rango de iniciales");
    printf("\nSelecciona una opcion: ");
    if(scanf("%d", &sub) != 1){
        limpiarBuffer();
        return;
    }
    limpiarBuffer();

    if(sub == 1){
        Libro clave;
        leerCadena("\nIngresa el nombre del autor: ", clave.autor, sizeof(clave.autor));

        Arbol *resultados = crearArbol(compararPorFechaYTitulo, imprimirLibro);
        buscarTodosHash(motor->tablaAutor, &clave, resultados);

        if(resultados->cantidad == 0){
            printf("\nNo se encontraron libros del autor '%s'.\n", clave.autor);
        }else{
            printf("\nLibros de %s ordenados por fecha (%d):", clave.autor, resultados->cantidad);
            imprimirEncabezadoTabla();
            imprimirArbolInOrden(resultados);
        }
        liberarArbol(resultados);
    }else if(sub == 2){
        char inf, sup;
        printf("\nInicial limite inferior (A-Z): ");
        scanf(" %c", &inf);
        limpiarBuffer();
        printf("Inicial limite superior (A-Z): ");
        scanf(" %c", &sup);
        limpiarBuffer();

        inf = (char)toupper((unsigned char)inf);
        sup = (char)toupper((unsigned char)sup);
        if(inf > sup){
            char aux = inf;
            inf = sup;
            sup = aux;
        }

        Arbol *resultados = crearArbol(compararPorAutorYTitulo, imprimirLibro);
        Libro clave;
        for(char c = inf; c <= sup; c++){
            clave.autor[0] = c;
            clave.autor[1] = '\0';
            buscarTodosHash(motor->tablaInicialAutor, &clave, resultados);
        }

        if(resultados->cantidad == 0){
            printf("\nNo hay autores entre '%c' y '%c'.\n", inf, sup);
        }else{
            printf("\nResultados [%c - %c] ordenados por inicial del autor (%d):", inf, sup, resultados->cantidad);
            imprimirEncabezadoTabla();
            imprimirArbolInOrden(resultados);
        }
        liberarArbol(resultados);
    }else{
        printf("\nOpcion invalida.\n");
    }
}

void menuBuscarFecha(MotorBusqueda *motor){
    int sub = 0;
    printf("\nBUSQUEDA POR FECHA DE PUBLICACION");
    printf("\n[1] Por anio exacto");
    printf("\n[2] Por rango de anios");
    printf("\nSelecciona una opcion: ");
    if(scanf("%d", &sub) != 1){
        limpiarBuffer();
        return;
    }
    limpiarBuffer();

    if(sub == 1){
        Libro clave;
        printf("\nIngresa el anio de publicacion: ");
        if(scanf("%d", &clave.fecha) != 1){
            limpiarBuffer();
            printf("\nAnio invalido.\n");
            return;
        }
        limpiarBuffer();

        Arbol *resultados = crearArbol(compararPorTitulo, imprimirLibro);
        buscarTodosHash(motor->tablaFecha, &clave, resultados);

        if(resultados->cantidad == 0){
            printf("\nNo hay libros publicados en %d.\n", clave.fecha);
        }else{
            printf("\nLibros de %d ordenados por titulo (%d):", clave.fecha, resultados->cantidad);
            imprimirEncabezadoTabla();
            imprimirArbolInOrden(resultados);
        }
        liberarArbol(resultados);
    }else if(sub == 2){
        int fechaInf = 0, fechaSup = 0;
        printf("\nAnio limite inferior: ");
        if(scanf("%d", &fechaInf) != 1){
            limpiarBuffer();
            return;
        }
        limpiarBuffer();
        printf("Anio limite superior: ");
        if(scanf("%d", &fechaSup) != 1){
            limpiarBuffer();
            return;
        }
        limpiarBuffer();

        if(fechaInf > fechaSup){
            int aux = fechaInf;
            fechaInf = fechaSup;
            fechaSup = aux;
        }

        Arbol *resultados = crearArbol(compararPorFechaYTitulo, imprimirLibro);
        Libro clave;
        for(int y = fechaInf; y <= fechaSup; y++){
            clave.fecha = y;
            buscarTodosHash(motor->tablaFecha, &clave, resultados);
        }

        if(resultados->cantidad == 0){
            printf("\nNo hay libros entre %d y %d.\n", fechaInf, fechaSup);
        }else{
            printf("\nLibros [%d - %d] ordenados por fecha y titulo (%d):", fechaInf, fechaSup, resultados->cantidad);
            imprimirEncabezadoTabla();
            imprimirArbolInOrden(resultados);
        }
        liberarArbol(resultados);
    }else{
        printf("\nOpcion invalida.\n");
    }
}

void mostrarEstadoTablas(MotorBusqueda *motor){
    HashQTable *tablas[] = {
        motor->tablaISBN,
        motor->tablaTitulo,
        motor->tablaInicialTitulo,
        motor->tablaAutor,
        motor->tablaInicialAutor,
        motor->tablaFecha
    };

    printf("\nEstado de las Tablas Hash:\n");
    for(int i = 0; i < 6; i++){
        double fc = ((double)tablas[i]->count / (double)tablas[i]->size) * 100.0;
        printf("  %-16s | Claves: %2zu | Tamano: %3zu | Factor de carga: %5.1f%%\n",
               tablas[i]->nombre, tablas[i]->count, tablas[i]->size, fc);
    }
}

void menuGestionAcervo(MotorBusqueda *motor){
    int sub = 0;
    printf("\nGESTION DE ACERVO");
    printf("\n[1] Eliminar libro por ISBN");
    printf("\n[2] Agregar nuevo libro");
    printf("\n[3] Ver factor de carga de tablas hash");
    printf("\nSelecciona una opcion: ");
    if(scanf("%d", &sub) != 1){
        limpiarBuffer();
        return;
    }
    limpiarBuffer();

    if(sub == 1){
        char isbn[25];
        leerCadena("\nIngresa el ISBN del libro a eliminar: ", isbn, sizeof(isbn));
        if(eliminarLibroPorISBN(motor, isbn) == 1){
            printf("\nLibro con ISBN '%s' eliminado de todas las tablas hash.\n", isbn);
        }else{
            printf("\nNo se encontro ningun libro con ISBN '%s'.\n", isbn);
        }
    }else if(sub == 2){
        char isbn[25], titulo[100], autor[80];
        int fecha = 0, disponible = 1;

        leerCadena("\nISBN: ", isbn, sizeof(isbn));
        Libro clave;
        strncpy(clave.isbn, isbn, sizeof(clave.isbn) - 1);
        clave.isbn[sizeof(clave.isbn) - 1] = '\0';
        if(buscarUnoHash(motor->tablaISBN, &clave) != NULL){
            printf("\nError: ya existe un libro registrado con ese ISBN.\n");
            return;
        }

        leerCadena("Titulo: ", titulo, sizeof(titulo));
        leerCadena("Autor: ", autor, sizeof(autor));
        printf("Anio de publicacion: ");
        if(scanf("%d", &fecha) != 1){
            limpiarBuffer();
            printf("\nAnio invalido.\n");
            return;
        }
        limpiarBuffer();
        printf("Disponible (1 = Si, 0 = No): ");
        if(scanf("%d", &disponible) != 1){
            limpiarBuffer();
            disponible = 1;
        }else{
            limpiarBuffer();
        }

        Libro *nuevo = crearLibro(isbn, titulo, autor, fecha, disponible != 0 ? 1 : 0);
        if(nuevo){
            insertarLibroEnMotor(motor, nuevo);
            printf("\nLibro agregado en todas las tablas hash.\n");
        }
    }else if(sub == 3){
        mostrarEstadoTablas(motor);
    }else{
        printf("\nOpcion invalida.\n");
    }
}

int main(void){
    MotorBusqueda motor;
    motor.tablaISBN = crearHashQTable("ISBN", 101, foldingISBN, compararISBN);
    motor.tablaTitulo = crearHashQTable("Titulo", 101, foldingTitulo, compararTituloExacto);
    motor.tablaInicialTitulo = crearHashQTable("InicialTitulo", 101, foldingInicialTitulo, compararInicialTitulo);
    motor.tablaAutor = crearHashQTable("Autor", 101, foldingAutor, compararAutorExacto);
    motor.tablaInicialAutor = crearHashQTable("InicialAutor", 101, foldingInicialAutor, compararInicialAutor);
    motor.tablaFecha = crearHashQTable("Fecha", 101, foldingFecha, compararFecha);

    cargarAcervoInicial(&motor);

    int opcion = -1;
    do{
        printf("\nMOTOR DE BUSQUEDA BIBLIOGRAFICO (%zu libros)", motor.tablaISBN->count);
        printf("\n[1] Buscar por ISBN");
        printf("\n[2] Buscar por Titulo");
        printf("\n[3] Buscar por Autor");
        printf("\n[4] Buscar por Fecha");
        printf("\n[5] Eliminar / Agregar libro (Gestion de Acervo)");
        printf("\n[0] Salir");
        printf("\nSelecciona una opcion: ");

        if(scanf("%d", &opcion) != 1){
            limpiarBuffer();
            opcion = -1;
            continue;
        }
        limpiarBuffer();

        switch(opcion){
            case 1:
                menuBuscarISBN(&motor);
                break;
            case 2:
                menuBuscarTitulo(&motor);
                break;
            case 3:
                menuBuscarAutor(&motor);
                break;
            case 4:
                menuBuscarFecha(&motor);
                break;
            case 5:
                menuGestionAcervo(&motor);
                break;
            case 0:
                printf("\nLiberando memoria y saliendo...\n");
                break;
            default:
                printf("\nOpcion invalida.\n");
                break;
        }
    }while(opcion != 0);

    liberarMotor(&motor);
    return 0;
}
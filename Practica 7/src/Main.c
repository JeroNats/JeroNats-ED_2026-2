// Hernandez Espinosa Jose Jeronimo
// 2212321

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Nodo.h"
#include "Heap.h"

void limpiarBuffer(){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

int main(void){
    srand((unsigned int)time(NULL));
    HeapImpresion *cola = crearHeap(10);
    int opcion = -1;

    do{
        imprimirTop5Heap(cola);
        printf("\n\nCOLA DE IMPRESION");
        printf("\n[0] CAMBIAR PRIORIDAD");
        printf("\n[1] MOSTRAR COLA DE IMPRESION");
        printf("\n[2] AGREGAR ARCHIVO");
        printf("\n[3] PROCESAR/IMPRIMIR ARCHIVO");
        printf("\n[4] ELIMINAR ARCHIVO");
        printf("\n[5] ELIMINAR TODOS LOS ARCHIVOS");
        printf("\n[6] TERMINAR PROGRAMA");
        printf("\nSelecciona una opcion: ");

        if(scanf("%d", &opcion) != 1){
            limpiarBuffer();
            opcion = -1;
            continue;
        }
        limpiarBuffer();

        switch(opcion){
            case 0:
                cambiarPrioridad(cola);
                printf("\nPrioridad invertida correctamente.\n");
                break;

            case 1:
                if(cola->cantidad == 0){
                    printf("\nLa cola de impresion esta vacia.\n");
                }else{
                    imprimirArregloHeap(cola);
                    printf("\nArbol:\n");
                    imprimirArbol_Pre_Orden(cola->raiz, 0, 'r');
                }
                break;

            case 2:{
                Archivo *nuevo = crearArchivoAleatorio();
                if(nuevo != NULL){
                    printf("\nArchivo generado: %s (%d paginas)\n", nuevo->nombre, nuevo->paginas);
                    insertarArchivo(cola, nuevo);
                }
                break;
            }

            case 3:{
                Archivo *impreso = procesarArchivo(cola);
                if(impreso == NULL){
                    printf("\nNo hay archivos pendientes por imprimir.\n");
                }else{
                    printf("\nImprimiendo archivo: %s (%d paginas)... Listo.\n", impreso->nombre, impreso->paginas);
                    free(impreso);
                }
                break;
            }

            case 4:
                if(cola->cantidad == 0){
                    printf("\nLa cola de impresion esta vacia.\n");
                }else{
                    int idxEliminar = -1;
                    imprimirArregloHeap(cola);
                    printf("\nIngresa el indice [0 - %d] del archivo a eliminar: ", cola->cantidad - 1);
                    if(scanf("%d", &idxEliminar) != 1){
                        limpiarBuffer();
                        printf("\nEntrada invalida.\n");
                    }else{
                        limpiarBuffer();
                        if(eliminarArchivoIndice(cola, idxEliminar) == 1){
                            printf("\nArchivo eliminado y Heap reordenado.\n");
                        }else{
                            printf("\nIndice fuera de rango.\n");
                        }
                    }
                }
                break;

            case 5:
                vaciarHeap(cola);
                printf("\nTodos los archivos han sido eliminados de la cola.\n");
                break;

            case 6:
                printf("\nLiberando memoria y terminando programa...\n");
                break;

            default:
                printf("\nOpcion invalida. Intenta de nuevo.\n");
                break;
        }
    }while(opcion != 6);

    liberarHeap(cola);
    return 0;
}
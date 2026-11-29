// Hernandez Espinosa Jose Jeronimo
// 2212321

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Nodo.h"
#include "Pila.h"
#include "Arbol.h"
#include "Infix.h"

#define MAX_EXPR 256

void limpiarBuffer(){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

int main(void){
    ArbolExpresion *arbol = crearArbolExpresion();
    char entradaCruda[MAX_EXPR];
    char infix[MAX_EXPR];
    char postfix[MAX_EXPR];
    int opcion = 0;

    do{
        printf("\n==============================================");
        printf("\n             ARBOL DE EXPRESION               ");
        printf("\n==============================================");
        printf("\n[1] Capturar expresion Infix y construir Arbol");
        printf("\n[2] Mostrar Postfix y recorridos del Arbol");
        printf("\n[3] Imprimir estructura del Arbol de Expresion");
        printf("\n[4] Evaluar expresion");
        printf("\n[5] Terminar el programa");
        printf("\n==============================================");
        printf("\nSelecciona una opcion: ");
        
        if(scanf("%d", &opcion) != 1){
            limpiarBuffer();
            opcion = 0;
            continue;
        }
        limpiarBuffer();

        switch(opcion){
            case 1:
                printf("\nIngresa la expresion en Infix: ");
                if(fgets(entradaCruda, MAX_EXPR, stdin) != NULL){
                    limpiarEspacios(entradaCruda, infix);

                    if(validarExpresion(infix) == 1){
                        liberarArbolExpresion(arbol);

                        infix_a_postfix(infix, postfix);
                        arbol->raiz = postfix_a_arbol(postfix);

                        if(arbol->raiz != NULL){
                            printf("\nExpresion valida.");
                            printf("\nInfix limpio : %s", infix);
                            printf("\nPostfix      : %s\n", postfix);
                        }
                    }
                }
                break;

            case 2:
                if(arbol->raiz == NULL){
                    printf("\nPrimero captura una expresion valida en la opcion 1.\n");
                }else{
                    printf("\nPostfix   : %s", postfix);
                    printf("\nInorden   : ");
                    imprimirExpresionInOrden(arbol->raiz);
                    printf("\nPreorden  : ");
                    imprimirExpresionPreOrden(arbol->raiz);
                    printf("\nPostorden : ");
                    imprimirExpresionPostOrden(arbol->raiz);
                    printf("\n");
                }
                break;

            case 3:
                if(arbol->raiz == NULL){
                    printf("\nPrimero captura una expresion valida en la opcion 1.\n");
                }else{
                    printf("\n--- Estructura del Arbol de Expresion ---\n");
                    imprimirArbol_Pre_Orden(arbol->raiz, 0, 'r');
                }
                break;

            case 4:
                if(arbol->raiz == NULL){
                    printf("\nPrimero captura una expresion valida en la opcion 1.\n");
                }else{
                    double valores[256] = {0.0};
                    int asignado[256] = {0};
                    int errorDivision = 0;

                    printf("\n--- Evaluacion de variables ---\n");
                    double resultado = evaluarArbol(arbol->raiz, valores, asignado, &errorDivision);
                    limpiarBuffer();

                    if(errorDivision == 0){
                        printf("\nResultado de la expresion [%s] = %.4lf\n", infix, resultado);
                    }
                }
                break;

            case 5:
                printf("\nLiberando memoria y terminando programa...\n");
                break;

            default:
                printf("\nOpcion invalida, intenta de nuevo.\n");
                break;
        }
    }while(opcion != 5);

    liberarArbolExpresion(arbol);
    free(arbol);
    return 0;
}
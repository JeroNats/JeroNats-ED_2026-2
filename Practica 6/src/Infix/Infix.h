// Hernandez Espinosa Jose Jeronimo
// 2212321

#ifndef INFIX_H
#define INFIX_H

#include "Nodo.h"

void limpiarEspacios(char origen[], char destino[]);
int validarParentesis(char infix[]);
int validarOperadoresBinarios(char infix[]);
int validarExpresion(char infix[]);
void infix_a_postfix(char infix[], char postfix[]);
NodoArbol *postfix_a_arbol(char postfix[]);
int esOperador(char c);
int precedencia(char operador);
int esOperando(char c);

#endif
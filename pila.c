#include <stdlib.h>
#include <stdio.h>
#include "pila.h"


// typedef struct elem{
//     char * lexema;
//     double nuevoValor;
// } elem;

// struct li {
//     elem *elementos;
//     unsigned longitud;
// };

// typedef struct li *pila;

void creaPila(pila *pila){
    pila->elementos = (elem *)malloc(10*sizeof(elem));
}
void destruyePila(pila *pila){
    free(pila->elementos);
}

void vaciarPila(pila *pila){
    pila->longitudActual = 0;
}

void insertarPila(pila *pila, elem nuevaActualizacion){
    pila->longitudActual++;
    int index = pila->longitudActual;
    if(index>(pila->longitudMaxima)){
        pila->longitudMaxima += 10;
        pila->elementos = (elem *)realloc(pila->elementos, (pila->longitudMaxima)*sizeof(elem));
    }
    pila->elementos[index-1] = nuevaActualizacion;
}


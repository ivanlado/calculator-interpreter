#ifndef TS_H
#define TS_H
#include "tabla_hash_encadenamiento.h"


void inicializarTS();
int buscarTS(compLexico *compLexico);
int buscarVariableTS(compLexico *comp);
int buscarTSporTipo(compLexico *comp, int compLexico);
void insertarTS(compLexico);
void finalizarTS();
int modificarVariableTS(char *lexema, double nuevoValor);
void imprimirVariables();
void borrarVariable(char * var);
void borrarVariables();

#endif

#include "ts.h"
#include <math.h>
#include "calculadora.h"
#include "calc.tab.h"


// Variable de la tabla de simbolos
TablaHash ts;

void help();
void workspace();
void clear();
void load();
void quit();

/*
 * Funcion para inicializar la tabla de simbolos
 */
void inicializarTS() {
    InicializarTablaHash(ts);
    compLexico keywords[] = {
            { NUM_CTE, "pi", { .numval=M_PI}},
            { NUM_CTE, "e", { .numval=exp(1)}},
            {FUNCION, "sin", { .funcval=(void *)sin}},
            {FUNCION, "cos", { .funcval=(void *)cos}},
            {FUNCION, "tan", { .funcval=(void *)tan}},
            {FUNCION, "log", { .funcval=(void *)log}},
            {FUNCION, "exp", { .funcval=(void *)exp}},
            {FUNCION, "sqrt", { .funcval=(void *)sqrt}},
            {COMANDO, "help", { .funcval=(void *)help}},
            {COMANDO, "clear", { .funcval=(void *)clear}},
            {COMANDO, "quit", { .funcval=(void *)quit}},
            {COMANDO, "load", { .funcval=(void *)load}},
            {COMANDO, "workspace", { .funcval=(void *)workspace}}
    };

    // Se añaden en la tabla de simbolos, reservando memoria para cada palabra dinamicamente
    for (int i = 0; i < sizeof(keywords) / sizeof(compLexico); i++) {
        char * keyword = keywords[i].lexema;
        int lexLen = (strlen(keyword)+1)*sizeof(char);
        // Se reserva memoria
        char * lexema = (char *) malloc(lexLen);
        // Se copia de la variable estatica a la dinamica
        strncpy(lexema, keyword, lexLen);
        keywords[i].lexema = lexema;
        insertarTS(keywords[i]);
    }



}

/*
 * Funcion para buscar obtener el componente lexico a partir del lexema en la tabla de simbolos
 */
int buscarTS(compLexico *comp) {
    return Busqueda(ts, comp->lexema, comp);
}

/*
 * Funcion para buscar obtener el componente lexico a partir del lexema, y filtrando
 * por el tipo de componente léxico, en la tabla de simbolos
 */
int buscarTSporTipo(compLexico *comp, int compLexico) {
    int bus = Busqueda(ts, comp->lexema, comp);
    bus = bus && comp->comp==compLexico;
    if(compLexico == VARIABLE) bus = bus && comp->inicializada;
    return bus;
}

/*
 * Funcion para inserta en tabla de simbolos un lexema con un componente lexico
 */
void insertarTS(compLexico elem) {
    InsertarHash(&ts, elem);
}

/*
 * Funcion para modificar el valor de una variable en la tabla de simbolos
 */
int modificarVariableTS(char *lexema, double nuevoValor) {
    compLexico comp;
    comp.lexema = lexema;
    int busqueda = buscarTS(&comp);
    if(busqueda){
        BorrarHash(&ts, lexema);
    }
    comp.vals.numval = nuevoValor;
    comp.inicializada = 1;
    insertarTS(comp);
    return busqueda;
}



/*
 * Funcion para finalizar la tabla de simbolos
 */
void finalizarTS() {
    DestruirTablaHash(ts);
}

/*
 * Funcion para imprimir las variables de la tabla de simbolos
 */
void imprimirVariables(){
    hashImprimirVariables(&ts);
}

/*
 * Funcion para borrar las variables de la tabla de simbolos
 */
void borrarVariables(char * var){
    if(var == NULL){
        // Si se pasa un null, se borran todas las variables
        hashBorrarVariables(&ts);
    } else{
        // Si se pasa un nombre de variable (argumento no nulo), se borra esa variable
        hashBorrarVariable(&ts, var);
    }
}
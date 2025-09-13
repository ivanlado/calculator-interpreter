#include "ts.h"
#include "lexico.h"
#include "calc.tab.h"

void yylex_destroy();
void initBison();
void finBison();

// Función para imprimir el menú de ayuda
void help(){
    printf("Interpréte matemático\n");
    printf("Este es comando de ayuda. Se disponen de las siguientes funciones:\n");
    printf("\t-quit() para cerrar el intérprete\n");
    printf("\t-load(\"nombreFichero\") para abrir un fichero\n");
    printf("\t-workspace() para imprimir las variables\n");
    printf("\t-clear() para borrar todas las variables\n");
    printf("\t-clear(nombreVariable) para borrar una variable concreta\n");
    printf("El intérprete puede realizar operaciones matemáticas +,-,*,/,^.\n");
    printf("Las funciones matemáticas de las que se dispone son: sin, cos, tan, sqrt, log, exp.\n");
    printf("Se disponen de dos constante: pi y e.\n");
}

// Función para cerrar el intérprete
void quit(){
    finBison();
    // Se libera memoria usada por la tabla de símbolos
    finalizarTS();
    // Se libera memoria usada por el codigo generado por flex
    yylex_destroy();
    exit(1);
}

// Función para cargar un fichero
void load(char * filename){
    abrirFichero(filename);
}

// Función para imprimir las variables
void workspace(){
    imprimirVariables();
}

// Función para borrar una variable concreta, o todas (si no se pasa parámetro)
void clear(char *var){
    borrarVariables(var);
}

// Función para inicializar el intérprete
void iniciarInterprete(){
    initBison();
    // Se inicializa la tabla de símbolos
    inicializarTS();
    // Se invoca el analizador sintactico
    yyparse();
}
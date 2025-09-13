/* Mini Calculator */
/* calc.y */

%{
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "ts.h"
#include "lexico.h"
#include "pila.h"


int yyerror(char *s);
int yylex(void);
void ponerEnColaModificacionTS(char * lexema, double nuevoValor);
void finLinea();
void nuevaLinea();

compLexico comp;
pila pilaActualizacionTS;
char isLeyendoFichero;
char auxError[100];

%}


%union{
  double numval;
  char* stringvar;
}

%start	input 

%token	<numval>	NUM EOF_VAL
%token	<stringvar>	COMP_STRING VARIABLE COMANDO FUNCION NUM_CTE
%type	<numval>	exp funcRet asignacion

%right	'='
%left	'+' '-' 
%left	'*' '/' 
%precedence	NEG
%right	'^'

%%

input: %empty {nuevaLinea();}
    | input line
;

line:
    '\n'
    | exp ';''\n' {nuevaLinea(); finLinea();}
    | exp '\n' { printf("%lf\n", $1); nuevaLinea(); finLinea();}
    | asignacion ';''\n' {nuevaLinea(); finLinea();}
    | asignacion '\n' { nuevaLinea(); finLinea();}
    | comando '\n' {nuevaLinea();}
    | comando ';''\n' {nuevaLinea();}
    | error '\n' { yyerrok; nuevaLinea();}
    | EOF_VAL {cerrarFichero();}
    ;

exp: NUM {$$ = $1;}
    | funcRet {$$ = $1;}
    | NUM_CTE {
        comp.lexema = $1;
        // Se busca en la tabla de símbolos la constante
        if(buscarTSporTipo(&comp, NUM_CTE)){
            $$ = comp.vals.numval;
        }
    }
    | VARIABLE {
        comp.lexema = $1;
        // Se busca en la tabla de simbolos la variable
        if(buscarTSporTipo(&comp, VARIABLE)){
            $$ = comp.vals.numval;
        } else{
            // Si no la variable no está en la TS, es que no ha sido declarada
            sprintf(auxError, "La variable %s no ha sido declarada", $1);
            yyerror(auxError);
            // Se emite un error, y se da por finalizado el análisis de la línea actual
            YYERROR;
        }
    }
    | exp '+' exp { $$ = $1 + $3;}
    | exp '-' exp { $$ = $1 - $3; }
    | exp '*' exp { $$ = $1 * $3; }
    | exp '/' exp { $$ = $1 / $3; }
    | '-' exp %prec NEG { $$ = -$2;}
    | exp '^' exp { $$ = pow($1, $3); }
    | '(' exp ')' { $$ = $2; }
    ;

asignacion:
    VARIABLE '=' exp {
        $$ = $3;
        ponerEnColaModificacionTS($1, $3);
    }

funcRet:
    FUNCION '(' exp ')' {
        comp.lexema = $1;
        if(buscarTS(&comp)){
            double (*fptr)() = (double (*)())comp.vals.funcval; 
            double result = (*fptr)($3);
            $$ = result;
        }
    }
    ;

comando:
    COMANDO '(' ')' {
        comp.lexema = $1;
        if(buscarTS(&comp)){
            (comp.vals.funcval)(NULL); 
        }
    }
    | COMANDO '(' VARIABLE ')' {
        comp.lexema = $1;
        // Se busca en la tabla de símbolos la función
        if(buscarTS(&comp)){
            (comp.vals.funcval)($3); 
        }
    }
    | COMANDO '('  COMP_STRING  ')' {
        comp.lexema = $1;
        // Se busca en la tabla de símbolos la función
        if(buscarTS(&comp)){
            (comp.vals.funcval)($3); 
        }
        free($3);
    }
    ;



%%


// Función para informar de errores sintácticos
int yyerror(char *s){
    printf("Error: %s\n", s);
    return 0;
}

/*
 * Con respecto a la modificacion de variables de la tabla de simbolos, para evitar situaciones
 * como en a=5), en primero se actualizaría a y después se detecta el error sintáctico, se ha escogido
 * la opción de actualizar la tabla de símbolos al final de la línea, cuando se detecta el fin de línea.
 * Para ello, se ha creado una pila de actualizaciones, que se vacía al final de la línea.
 * La funcion ponerEnColaModificacionTS, añade a la pila una actualización de la TS.
 * La funcion finLinea, vacía la pila y realiza las actualizaciones.
 * De esta forma, también se procesan correctamente situaciones como b = (a=5)+11), ya que ni a ni b se actualizan
 */   

// Función que se ejecuta al inicio del análisis sintáctico
void initBison(){
    creaPila(&pilaActualizacionTS);
    isLeyendoFichero = 0;
}

// Funcion que añade a la pila una actualización de la TS.
void ponerEnColaModificacionTS(char * lexema, double nuevoValor){
    elem nuevaActualizacion;
    nuevaActualizacion.lexema = lexema;
    nuevaActualizacion.nuevoValor = nuevoValor;
    // Se inserta en la pila de actualizaciones pendientes
    insertarPila(&pilaActualizacionTS, nuevaActualizacion);
}

// Funcion que vacía la pila y realiza las actualizaciones.
void finLinea(){
    elem actualizacion;
    // Se recorren los elementos de la pila
    for(int i=0; i<pilaActualizacionTS.longitudActual; i++){
        actualizacion = pilaActualizacionTS.elementos[i];
        // Se realiza la actualización
        modificarVariableTS(actualizacion.lexema, actualizacion.nuevoValor);
    }
    // Se vacía la pila
    vaciarPila(&pilaActualizacionTS);
}

// Funcion para que el lexer avise de que se está leyendo un fichero y no la entrada estandar
void seAbrioFichero(){
    isLeyendoFichero = 1;
}

// Funcion para que el lexer avise de que se está leyendo la entrada estandar y ya no el fichero
void seCerroFichero(){
    isLeyendoFichero = 0;
    nuevaLinea();
}

void nuevaLinea(){
    if(!isLeyendoFichero) printf("> ");
}

void finBison(){
    destruyePila(&pilaActualizacionTS);
}




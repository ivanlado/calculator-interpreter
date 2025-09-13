
%{
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "lexico.h"
#include "calc.tab.h"
#include "ts.h"

void yyerror(char *s);
void seAbrioFichero();
void seCerroFichero();
%}

%array
%option noyywrap noinput nounput 

DIGITO [0-9]
LETRA [a-zA-Z]

IDSTART ({LETRA}|_)
ID {IDSTART}({IDSTART}|{DIGITO})*

IGNORAR [ ]
RET "\n"

STRING1 \"(.|"\"")*\"
STRING2 \'(.|"\'")*\''
STRING {STRING1}|{STRING2} 

TOKENSIMPLE "/"|"."|"&"|"|"|"-"|"+"|"<"|">"|"!"|"("|")"|"["|"]"|"?"|","|";"|":"|"$"|"="|"*"|"%"|"^"|"~"|"@"|"#"|"{"|"}"
TOKENDOBLEMASMAS "++"
TOKENDOBLEMASIGUAL "+="
TOKENDOBLEIGUALIGUAL "=="

INTDECIMAL 0|[1-9][0-9_]*
BINARIOS 0b[0-1_]*
INT {INTDECIMAL}|{BINARIOS}

DECIMALDIGITSNOSINGLEUS ([0-9][0-9_]*)|([0-9_]*[0-9])
DECIMALNOSTARTINGUS [0-9][0-9_]*

EXP [eE][+-]?{DECIMALDIGITSNOSINGLEUS}
LEADINGDECIMAL {INTDECIMAL}|0{DECIMALDIGITSNOSINGLEUS}

FLOAT1 {LEADINGDECIMAL}?"."{DECIMALNOSTARTINGUS}{EXP}?
FLOAT2 {LEADINGDECIMAL}{EXP}
FLOAT3 {LEADINGDECIMAL}"."
FLOAT {FLOAT1}|{FLOAT2}|{FLOAT3}



%%

{IGNORAR} /* ignorar*/
{RET} return '\n';

{ID} {
        compLexico comp;
        comp.lexema = yytext;
        if(buscarTS(&comp)){
            // Si el lexema esta en la tabla de simbolos
            yylval.stringvar = comp.lexema;
            return comp.comp;
        } else{
            // Si lexema no está en la tabla de simbolos, se añade
            int lexLen = (strlen(yytext) + 1) * sizeof(char);
            comp.comp = VARIABLE;
            comp.lexema = (char *) malloc(lexLen);
            comp.inicializada = 0;
            strncpy(comp.lexema, yytext, lexLen);
            comp.lexema[lexLen-1] = '\0';
            // Se añade en la ts
            insertarTS(comp);
            yylval.stringvar = comp.lexema;
            return comp.comp;
        }
}

{TOKENSIMPLE} {return (int) *yytext;}

{STRING} {
        int lexLen = (strlen(yytext) - 1) * sizeof(char);
        yylval.stringvar = (char *) malloc(lexLen);
        strncpy(yylval.stringvar, &yytext[1], lexLen-1);
        yylval.stringvar[lexLen-1] = '\0';
        return COMP_STRING;
    }

{INT} {yylval.numval= atof(yytext); return NUM;}
{FLOAT} {yylval.numval= atof(yytext); return NUM;}

<<EOF>> {return EOF_VAL;}



%%

/* Metodo abrir fichero*/
void abrirFichero(char *fileName){
    FILE *fp = fopen(fileName, "r");
    // Se comprueba que el fichero se ha abierto correctamente
    if(fp == NULL){
        yyerror("Error al abrir el fichero\n");
	} else{
        seAbrioFichero();
        // Se establece el fichero como la entrada del analizador léxico
        yyin = fp;
    }
}

/* Operaciones de finalizacion de fihcero*/
void cerrarFichero(){
    seCerroFichero();
    // Se cierra el fichero
    fclose(yyin);
    // Se estable la entrada estándar como la entrada del analizador léxico
    yyrestart(stdin);
}
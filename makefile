compilar: 
	flex calc.lex
	bison -d -v calc.y
	gcc  -Wall -o ejecutable *.c -lfl -lm
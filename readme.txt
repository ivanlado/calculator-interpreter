Para compilar, se ha creado un makefile. Para usarlo, ejecutar en una terminal: make
Se generará un ejecutable llamado "ejecutable". Para ejecutarlo, usar ./ejecutable

Se ha añadido un fichero de prueba, llamado input.txt, con el objetivo de poder probar
el comando load.

NOTA: Con respecto a la implementación de la tabla de símbolos (TS), 
se ha optado por usar una tabla hash con encadenamiento. La ventaja de esta estructura
de datos, es que el acceso es constante. Además, eliminar un elemento buscándola por su
lexema, también es constante. No obstante, para esta práctica fue necesario implementar
un comando clear, que eliminase todas las variables. Para ello, fue necesario recorrer
la tabla hash completa (más de 10000 posiciones), y dentro de cada posición recorrer la
lista enlazada, para buscar elementos que fuesen variables. Como puede parecer por eficiente,
se pensaron alternativas:

-Tener un lista con los lexemas de todas la variable: seguimos teniendo el mismo problema para la búsqueda.
-En vez de una lista, usar una estructura más eficiente para las búsquedas, como un árbol. 
 Esta solución sería prácticamente igual a tener dos TS, así que la descartamos.

Teniendo en cuenta que en un intérprete la operacion de borrar todas las variables es relativamente
inusual, se ha optado por la solución trivial: recorrer toda la tabla hash.

En caso de que se quisiese optimizar, para contextos en los que operación de eliminar todas las variables,
se podría optar por tener un arbol con los lexemas de las variables.

#include "tabla_hash_encadenamiento.h"
#include "calc.tab.h"

/* TABLA HASH CON ENCADENAMIENTO */

/* CREAR TABLA VACIA */
void InicializarTablaHash(TablaHash t)
{
    int i;
    for (i = 0; i < Tam; i++)
        crea(&t[i]);
}

/* DESTRUIR TABLA */
void DestruirTablaHash(TablaHash t)
{
    int i;
    for (i = 0; i < Tam; i++)
        destruye(&t[i]);
}

/* FUNCION HASH 2 */
int Hash(char *cad)
{
    int i, suma = 0;
    for (i = strlen(cad) - 1; i >= 0; i--)
    {
        suma = (suma * 256 + cad[i]) % Tam;
    }
    return suma;
}

/* BUSCA UN ELEMENTO CON LA CLAVE INDICADA EN LA TABLA HASH, Y LO DEVUELVE,
 * ADEMAS DE INDICAR CON 1 QUE EXISTE EL ELEMENTO, Y CON 0 QUE NO ESTA EN LA TABLA */
int Busqueda(TablaHash t, char *clavebuscar, compLexico *compLex)
{
    posicion p;
    int enc = 0;
    struct compLexico ele;
    int pos = Hash(clavebuscar);

    p = primero(t[pos]);
    enc = 0;

    while (p != fin(t[pos]) && !enc)
    {
        recupera(t[pos], p, &ele);
        if (strcmp(ele.lexema, clavebuscar) == 0)
        {
            enc = 1;
            *compLex = ele;
        }
        else
        {
            p = siguiente(t[pos], p);
        }
    }

    return enc;
}

/* DEVUELVE 1 SI EL ELEMENTO e ESTA EN LA TABLA Y 0 SI NO LO ESTA */
int MiembroHash(TablaHash t, char *clavebuscar)
{
    posicion p;
    int enc;
    compLexico elemento;
    int pos = Hash(clavebuscar);
    p = primero(t[pos]);
    enc = 0;
    while (p != fin(t[pos]) && !enc)
    {
        recupera(t[pos], p, &elemento);
        if (strcmp(clavebuscar, elemento.lexema) == 0)
            enc = 1;
        else
            p = siguiente(t[pos], p);
    }

    return enc;
}

/* INSERTA UN ELEMENTO EN LA TABLA HASH: AL PRINCIPIO DE LA LISTA EN LA
 * POSICION INDICADA POR LA FUNCION HASH */
void InsertarHash(TablaHash *t, compLexico elemento)
{
    int pos;
    pos = Hash(elemento.lexema);
    inserta(&(*t)[pos], primero((*t)[pos]), elemento);
}

/* Elimina de la tabla el elemento con la lexema indicada */
void BorrarHash(TablaHash *t, char *claveborrar)
{
    posicion p;
    compLexico elemento;
    int pos = Hash(claveborrar);

    p = primero((*t)[pos]);
    recupera((*t)[pos], p, &elemento);
    while (p != fin((*t)[pos]) && strcmp(claveborrar, elemento.lexema))
    {
        p = siguiente((*t)[pos], p);
        recupera((*t)[pos], p, &elemento);
    }
    if (p != fin((*t)[pos]))
        suprime(&(*t)[pos], p);
}

/* Elimina todas las variables de la tabla hash*/
void hashBorrarVariables(TablaHash *t)
{
    posicion p;
    int borrado = 0;
    compLexico elemento;
    for (int pos = 0; pos < Tam; pos++)
    {
        if ((*t)[pos]->longitud == 0)
        {
            continue;
        }
        p = primero((*t)[pos]);
        recupera((*t)[pos], p, &elemento);
        while (p != fin((*t)[pos]))
        {
            recupera((*t)[pos], p, &elemento);
            // Se comprueba que sea una variable
            if (elemento.comp == VARIABLE)
            {
                borrado = 1;
                suprime(&(*t)[pos], p);
                free(elemento.lexema);
            }
            if (!borrado)
            {
                p = siguiente((*t)[pos], p);
            }
            else
            {
                borrado = 0;
            }
        }
    }
}

/* Se borra una variable concreta, filtrando por lexema. Tiene que ser una variable, si es función, cte u otra cosa no la borra*/
void hashBorrarVariable(TablaHash *t, char *var)
{
    posicion p;
    int borrado = 0;
    compLexico elemento;
    for (int pos = 0; pos < Tam; pos++)
    {
        if ((*t)[pos]->longitud == 0)
        {
            continue;
        }
        p = primero((*t)[pos]);
        recupera((*t)[pos], p, &elemento);
        while (p != fin((*t)[pos]))
        {
            recupera((*t)[pos], p, &elemento);
            if (elemento.comp == VARIABLE && !strcmp(var, elemento.lexema))
            {
                borrado = 1;
                suprime(&(*t)[pos], p);
                free(elemento.lexema);
                return;
            }
            if (!borrado)
            {
                p = siguiente((*t)[pos], p);
            }
            else
            {
                borrado = 0;
            }
        }
    }
}

/* Imprime todas las variables de la tabla hash. Tiene que ser variable, si es cte o función no las imprime*/
void hashImprimirVariables(TablaHash *t)
{
    posicion p;
    compLexico elemento;
    for (int pos = 0; pos < Tam; pos++)
    {
        if ((*t)[pos]->longitud == 0)
        {
            continue;
        }
        p = primero((*t)[pos]);
        recupera((*t)[pos], p, &elemento);
        while (p != fin((*t)[pos]))
        {
            recupera((*t)[pos], p, &elemento);
            if (elemento.comp == VARIABLE && elemento.inicializada)
            {
                printf("Variable: %s = %lf\n", elemento.lexema, elemento.vals.numval);
            }
            p = siguiente((*t)[pos], p);
        }
    }
}
typedef struct elem{
    char * lexema;
    double nuevoValor;
} elem;

struct li {
    elem *elementos;
    unsigned longitudActual;
    unsigned longitudMaxima;
};

typedef struct li pila;

void creaPila(pila *pila);
void destruyePila(pila *pila);
void vaciarPila(pila *pila);
void insertarPila(pila *pila, elem nuevaActualizacion);
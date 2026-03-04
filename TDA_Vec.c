#include "TDA_Vec.h"

void vector_crear(tVector* vec, size_t tam_elem)
{
    vec->tam_elem = tam_elem;
    vec->datos = malloc(CAP_INICIAL * tam_elem);
    vec->cap = (vec->datos != NULL) ? CAP_INICIAL : 0;
    vec->ce = 0;
}

void vector_destruir(tVector* vec)
{
    free(vec->datos);
    vec->datos = NULL;
    vec->cap = 0;
    vec->ce = 0;
    vec->tam_elem = 0;
}

int vector_redimensionar(tVector* vec, size_t nueva_capacidad)
{
    void* nuevos = realloc(vec->datos, nueva_capacidad * vec->tam_elem);
    if (!nuevos) return 0;

    vec->datos = nuevos;
    vec->cap = nueva_capacidad;
    return 1;
}

int vector_agregar(tVector* vec, const void* nuevo)
{
    if (vec->cap == vec->ce)
    {
        if (!vector_redimensionar(vec, vec->cap * 2))
            return 0;
    }
    void* destino = (char*)vec->datos + vec->ce * vec->tam_elem;
    memcpy(destino, nuevo, vec->tam_elem);
    vec->ce++;
    return 1;
}

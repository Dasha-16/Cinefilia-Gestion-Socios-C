#ifndef TDA_VEC_H_INCLUDED
#define TDA_VEC_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAP_INICIAL 10

typedef struct{
    void* datos;
    size_t tam_elem;
    size_t cap;
    size_t ce;
}tVector;

void vector_crear(tVector* vec, size_t tam_elem);
void vector_destruir(tVector* vec);
int vector_redimensionar(tVector* vec, size_t nueva_capacidad);
int vector_agregar(tVector* vec, const void* nuevo);

#endif // TDA_VEC_H_INCLUDED

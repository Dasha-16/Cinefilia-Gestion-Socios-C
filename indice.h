#ifndef INDICE_H_INCLUDED
#define INDICE_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "validaciones.h"

#define CANTIDAD_ELEMENTOS 100
#define INCREMENTO 1.3
#define OK 1
#define ERROR 0
#define NO_EXISTE -1

typedef struct
{
    t_fecha fecha;
    unsigned nro_reg;
}t_reg_indice_fech;

typedef struct
{
    unsigned nro_reg;
    long dni;

} t_reg_indice;

typedef struct
{
    void *vindice;
    unsigned cantidad_elementos_actual;
    unsigned cantidad_elementos_maxima;

} t_indice;

void indice_crear(t_indice *indice, size_t nmemb, size_t tamanyo);
void indice_redimensionar(t_indice *indice, size_t nmemb, size_t tamanyo);
int indice_insertar (t_indice *indice, const void *registro, size_t tamanyo, int (*cmp)(const void *, const void *));
int indice_eliminar(t_indice *indice, const void *registro, size_t tamanyo, int (*cmp)(const void *, const void *));
int indice_buscar (const t_indice *indice, const void *registro, size_t nmemb, size_t tamanyo, int (*cmp)(const void *, const void *));
int indice_vacio(const t_indice *indice);
int indice_lleno(const t_indice *indice);
void indice_vaciar(t_indice* indice);
int indice_cargar(const char* path, t_indice* indice, void *vreg_ind, size_t tamanyo, int (*cmp)(const void *, const void *));

int indice_cargar_fecha(const char* path, t_indice* indice, void *vreg_ind, size_t tamanyo, int (*cmp)(const void *, const void *));
int indice_insertar_antig(t_indice *indice, const void *registro, size_t tamanyo, int (*cmp)(const void *, const void *));

int cmpIndicePorDNI(const void *a, const void *b);
int cmpPlan(const void*a, const void* b);

int cmpIndicePorFechaCuota(const void*a, const void* b);
int cmp_fech(const t_fecha *f1, const t_fecha *f2);

t_fecha restarFecha(t_fecha hoy, int d);
//int leerMaestro(char* );

#endif // INDICE_H_INCLUDED

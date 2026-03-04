#ifndef SEGUNDAPARTE_H_INCLUDED
#define SEGUNDAPARTE_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "validaciones.h"
#include "indice.h"

int alta_miembro(const char* pathMaestro, const char* pathIndice, t_indice* indice, size_t tamanyo, int (*cmp)(const void*, const void*));
int baja_miembro(const char* pathMaestro, const char* pathIndice, t_indice* indice, size_t tamanyo, int (*cmp)(const void*, const void*));
int modificacion_miembro(const char* pathMaestro, const char* pathIndice, t_indice* indice, size_t tamanyo, int (*cmp)(const void*, const void*));
int buscarInfoMiembro(const char* pathMaestro,t_indice* indice, size_t tamanyo, int (*cmp)(const void*, const void*));
int MostrarMiembrosPorDni(const char* pathMaestro, const t_indice* indice, size_t tamanyo);
int agrupar(const char* pathMaestro,const t_indice* indice, size_t tamanyo,int (*cmp)(const void*a,const void*b));
int mostrarListadoMorosos(const char* pathMaestro, const t_indice* indice, size_t tamanyo);

#endif // SEGUNDAPARTE_H_INCLUDED

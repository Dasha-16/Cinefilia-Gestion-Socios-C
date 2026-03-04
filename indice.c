#include "indice.h"

void indice_crear(t_indice *indice, size_t nmemb, size_t tamanyo)
{

    indice->vindice = malloc(nmemb*tamanyo);
    if(!indice->vindice)
    {
        puts("Error con creacion de vector indice");
        return;
    }

    indice->cantidad_elementos_actual = 0;
    indice->cantidad_elementos_maxima = nmemb;


}

void indice_redimensionar(t_indice *indice, size_t nmemb, size_t tamanyo)
{

    void *vectorPrueba;

    size_t nuevoTam = (size_t)(nmemb * INCREMENTO);
    vectorPrueba = realloc(indice->vindice, nuevoTam * tamanyo);

    if(!vectorPrueba)
    {
        puts("Error con redimension de vector indice");
        return;
    }

    indice->vindice = vectorPrueba;
    indice->cantidad_elementos_maxima=nuevoTam;


}

int indice_insertar(t_indice *indice, const void *registro, size_t tamanyo, int (*cmp)(const void *, const void *))
{
    if (indice->cantidad_elementos_actual == indice->cantidad_elementos_maxima)
    {
        indice_redimensionar(indice, indice->cantidad_elementos_maxima, tamanyo);
    }

    // Si el índice está vacío -- simplemente copio el primer registro
    if (indice->cantidad_elementos_actual == 0)
    {
        memcpy(indice->vindice, registro, tamanyo);
        indice->cantidad_elementos_actual = 1;
        return OK;
    }

    char* base = (char*)indice->vindice;
    char* fin  = base + (indice->cantidad_elementos_actual - 1) * tamanyo;
    char* i    = base;

    // Avanzo hasta encontrar la posición correcta
    while (i <= fin && cmp(i, registro) < 0)
    {
        i += tamanyo;
    }

    // Si es duplicado, salgo
    if (i <= fin && cmp(i, registro) == 0)
    {
        puts("Clave Duplicada");
        return ERROR;
    }

    // Desplazo a la derecha desde 'i' para hacer lugar
    memmove(i + tamanyo, i, (fin - i) + tamanyo);
    memcpy(i, registro, tamanyo);

    indice->cantidad_elementos_actual++;
    return OK;
}


///Arranca a buscar desde la mitad del vector. Si no encuentra se mueve a la derecha o izquierda.
int indice_buscar (const t_indice *indice, const void *registro, size_t nmemb, size_t tamanyo, int (*cmp)(const void *, const void *))
{
    int inicio = 0;
    int fin = (int)indice->cantidad_elementos_actual - 1;
    char* base = (char*)indice->vindice;
    t_reg_indice* r;

    while(inicio <= fin)
    {
        int medio = (inicio + fin) / 2;
        void* actual = base + medio * tamanyo;
        int comp = cmp(actual, registro);
        if(comp == 0)
        {
            r = (t_reg_indice*)actual;
            return (int)r->nro_reg;
        }
        else if(comp < 0)
        {
            inicio = medio + 1;
        }
        else
        {
            fin = medio - 1;
        }
    }
    return NO_EXISTE;
}


int indice_eliminar(t_indice *indice, const void *registro, size_t tamanyo, int (*cmp)(const void *, const void *))
{
    int inicio = 0;
    int fin = indice->cantidad_elementos_actual - 1; ///reutilizar funcion de busqueda
    char *base = (char *)indice->vindice;

    while (inicio <= fin)
    {
        int medio = (inicio + fin) / 2;
        char *actual = base + medio * tamanyo;

        int res = cmp(actual, registro);

        if (res == 0) ///Si el registro que envie coincide con alguno del que se encuentra en el indice, lo elimino.
        {
            // Mueve todo lo que está a la derecha una posición hacia la izquierda
            memmove(actual, actual + tamanyo, (indice->cantidad_elementos_actual - medio - 1) * tamanyo);
            indice->cantidad_elementos_actual--;
            return OK;
        }
        else if (res < 0)
            inicio = medio + 1; //sino me muevo a la derecha
        else
            fin = medio - 1; //o izquierda
    }

    return NO_EXISTE;
}


int indice_vacio(const t_indice *indice)
{
    if(indice->cantidad_elementos_actual == 0)
    {

        return OK;

    }
    else
    {

        return ERROR;

    }
}


int indice_lleno(const t_indice *indice)
{
    if(indice->cantidad_elementos_actual == indice->cantidad_elementos_maxima)
    {

        return OK;

    }
    else
    {

        return ERROR;

    }
}

void indice_vaciar(t_indice *indice)
{
    indice->cantidad_elementos_actual = 0;

}

int indice_cargar(const char* path, t_indice* indice, void *vreg_ind, size_t tamanyo, int (*cmp)(const void *, const void *))
{

    FILE* pf1 = fopen(path,"rb");
    if(!pf1)
    {

        printf("Error al abrir %s\n",path);
        return ERROR;

    }

    FILE* pf2 = fopen("indice.bin","wb");
    if(!pf2)
    {

        printf("Error al abrir archivo indice\n");
        return ERROR;

    }
    t_reg_indice reg;
    t_miembro miembro;
    size_t cantFisica;
    long pos = 0; // posición física en el archivo

    // calculo cantidad registros físicos en el maestr
    fseek(pf1, 0, SEEK_END);
    cantFisica = ftell(pf1) / sizeof(t_miembro);
    rewind(pf1);

    // reservamos espacio para todos
    indice_crear(indice, cantFisica, sizeof(t_reg_indice));

    while(fread(&miembro, sizeof(t_miembro), 1, pf1) == 1)
    {
        // pos siempre avanza porq representa la posición física del registro en el archivo
        if (miembro.Estado == 'A') {

            reg.dni = miembro.DNI;
            reg.nro_reg = (unsigned)pos; // la posición física real del maestro
            indice_insertar(indice, &reg, sizeof(reg), cmp);
        }
        pos++;
    }

    fwrite(indice->vindice, sizeof(t_reg_indice), indice->cantidad_elementos_actual, pf2);

    fclose(pf1);
    fclose(pf2);
    return OK;


}

int cmpIndicePorDNI(const void *a, const void *b)
{
    const t_reg_indice *r1 = (const t_reg_indice *)a;
    const t_reg_indice *r2 = (const t_reg_indice *)b;

    if (r1->dni < r2->dni)
        return -1;
    else if (r1->dni > r2->dni)
        return 1;
    return 0;
}


int cmpPlan(const void* a, const void* b)
{
    const t_miembro *m1 = (const t_miembro *)a;
    const t_miembro *m2 = (const t_miembro *)b;

    int cmpPlan = strcmp(m1->Plan, m2->Plan);
    if (cmpPlan == 0)
    {
        // Si tienen el mismo plan, ordenar por DNI ascendente
       return(m1->DNI - m2->DNI);

    }

    return cmpPlan;
}


int indice_cargar_fecha(const char* path, t_indice* indice, void *vreg_ind, size_t tamanyo, int (*cmp)(const void *, const void *))
{
    FILE* pf1 = fopen(path,"rb");
    if(!pf1)
    {

        printf("Error al abrir %s\n",path);
        return ERROR;

    }

    FILE* pf2 = fopen("indice_fech.bin","wb");
    if(!pf2)
    {

        printf("Error al abrir archivo indice\n");
        return ERROR;

    }
    t_reg_indice_fech reg;
    t_miembro miembro;
    size_t cantFisica;
    long pos = 0; // posici n f sica en el archivo

    // calculo cantidad registros fisicos en el maestr
    fseek(pf1, 0, SEEK_END);
    cantFisica = ftell(pf1) / sizeof(t_miembro);
    rewind(pf1);

    // reservamos espacio para todos
    indice_crear(indice, cantFisica, sizeof(t_reg_indice_fech));

    t_fecha fecha_proceso={7, 11, 2025}; ////// lo pongo a mano para que sin importar el dia de correcion, se manentengan los mismos resultados
    //t_fecha fecha_proceso=obtenerFechaActual(); -> esta traeria la fecha de hoy


    t_fecha fechaLim=restarFecha(fecha_proceso,90);

    while(fread(&miembro, sizeof(t_miembro), 1, pf1) == 1)
    {
        // pos siempre avanza porq representa la posici n f sica del registro en el archivo
        if (miembro.Estado == 'A' && cmp_fech(&miembro.FechaUltimaCuotaPaga,&fechaLim)<0)
        {
            reg.fecha = miembro.FechaUltimaCuotaPaga;
            reg.nro_reg = (unsigned)pos; // la posici n f sica real del maestro
            indice_insertar_antig(indice, &reg, sizeof(reg), cmp);
        }
        pos++;
    }

    fwrite(indice->vindice, sizeof(t_reg_indice_fech), indice->cantidad_elementos_actual, pf2);

    fclose(pf1);
    fclose(pf2);
    return OK;
}

int indice_insertar_antig(t_indice *indice, const void *registro, size_t tamanyo, int (*cmp)(const void *, const void *))
{
    if (indice->cantidad_elementos_actual == indice->cantidad_elementos_maxima)
    {
        indice_redimensionar(indice, indice->cantidad_elementos_maxima, tamanyo);
    }

    // Si el  ndice est  vac o -- simplemente copio el primer registro
    if (indice->cantidad_elementos_actual == 0)
    {
        memcpy(indice->vindice, registro, tamanyo);
        indice->cantidad_elementos_actual = 1;
        return OK;
    }

    char* base = (char*)indice->vindice;
    char* fin  = base + (indice->cantidad_elementos_actual - 1) * tamanyo;
    char* i    = base;

    // Avanzo hasta encontrar la posici n correcta, asi mi indice queda ordenado
    while (i <= fin && cmp(i, registro) < 0)
    {
        i += tamanyo;
    }

    // Desplazo a la derecha desde 'i' para hacer lugar
    memmove(i + tamanyo, i, (fin - i) + tamanyo);
    memcpy(i, registro, tamanyo);

    indice->cantidad_elementos_actual++;


    return OK;
}



int cmpIndicePorFechaCuota(const void*a, const void* b)
{
    const t_reg_indice_fech *r1 = (const t_reg_indice_fech *)a;
    const t_reg_indice_fech *r2 = (const t_reg_indice_fech *)b;

    int c = cmp_fech(&r1->fecha,&r2->fecha);
    if(c!=0) return c;

    return 0;

}

int cmp_fech(const t_fecha *f1, const t_fecha *f2)
{
    if (f1->anio != f2->anio)
        return f1->anio - f2->anio;

    if (f1->mes != f2->mes)
        return f1->mes - f2->mes;

    return f1->dia - f2->dia;
}


t_fecha restarFecha(t_fecha hoy, int d)
{
    int diasMes[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

    hoy.dia-=90;

    while(hoy.dia<0)
    {
        hoy.mes--;
        hoy.dia=diasMes[hoy.mes]+hoy.dia;
        if(hoy.mes<=0)
        {
            hoy.anio--;
            hoy.mes=12;
        }
    }

    return hoy;
}


/*
void mostrar_indice()
{
    indice_cargar(nombreArchivo, &VecIndice, VecReg, sizeof(t_reg_indice), cmp);

    t_reg_indice *v = (t_reg_indice *)VecIndice.vindice;
    for (int i = 0; i < VecIndice.cantidad_elementos_actual; i++)
    {
        printf("%02d/%02d/%04d %u\n", v[i].fech.dia, v[i].fech.mes, v[i].fech.anio, v[i].nro_reg);
    }
}
*/

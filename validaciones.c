#include "validaciones.h"
#include "indice.h"
#include "TDA_Vec.h"
#include "SegundaParte.h"

int leerEnteroSeguro(int min, int max) ///agregamos esta funcion para validar que se ingresen siempre valores correctos en un intervalo correcto.
{                                       ///de no respetar lo pedido, se limpia lo del buffer y se vuelve a solicitar un valor.
    int num;
    char c;

    while (1)
    {
        if (scanf("%d", &num) == 1 && num >= min && num <= max)
        {
            while ((c = getchar()) != '\n' && c != EOF);
            return num;
        }

        printf("Entrada invalida. Ingrese un numero entre %d y %d: ", min, max);
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

int manejoInicialArchivos()
{

    t_fecha hoy=obtenerFechaActual();

    //Busca en la carpeta que no exista algun archivo ya procesado.
    if (existe_algun_archivo_procesado())
    {
        // Existe: NO proceses el .txt
        puts("Ya existe al menos un archivo procesado; no se vuelve a procesar el .txt.");
    }
    else
    {
        // No existe, es la primera vez: generar/procesar desde texto
        procesaArchivo("miembros.txt",hoy);
    }

    int op;

    printf("Desea procesar la fecha actual? [ingrese 1 para Si - ingrese 0 para No]");
    op = leerEnteroSeguro(0,1);

    if(op==0)
    {
        printf("Ingresar fecha que desea procesar: [dd mm aaaa]");
        scanf("%d %d %d",&hoy.dia,&hoy.mes,&hoy.anio);
        while(!esFechaValida(hoy))
        {
            printf("Ingresar fecha que desea procesar: [dd mm aaaa]");
            scanf("%d %d %d",&hoy.dia,&hoy.mes,&hoy.anio);
        }

        if(verificarArchivoProcesado(hoy)==0) return ERROR; //si pide un archivo que no existe, le da error.
    }
    else
    {
        if(verificarArchivoProcesado(hoy)==0)
        {
            procesar_Archivo_actual(); //si pide el archivo de hoy y no existe, lo genera a partir del ultimo procesado.
        }
    }



    return OK;


}


int eleccionOpciones()
{

    t_fecha hoy=obtenerFechaActual();

    char nombreArchivo[100];
    sprintf(nombreArchivo, "miembros-VC-%04d-%02d-%02d.bin",hoy.anio, hoy.mes, hoy.dia);

    t_indice VecIndice;
    t_reg_indice VecRegistro[CANTIDAD_ELEMENTOS];

    t_indice VecIndice_fecha;
    t_reg_indice_fech VecRegistroFecha[CANTIDAD_ELEMENTOS];

    int accion;

    indice_cargar(nombreArchivo, &VecIndice, VecRegistro, sizeof(t_reg_indice), cmpIndicePorDNI);
    indice_cargar_fecha(nombreArchivo, &VecIndice_fecha, VecRegistroFecha, sizeof(t_reg_indice_fech), cmpIndicePorFechaCuota);

    puts("Que desea hacer?\n");
        printf("1. Alta\n");
        printf("2. Baja\n");
        printf("3. Modificacion\n");
        printf("4. Mostrar informacion de un miembro\n");
        printf("5. Listado de miembros ordenados por DNI\n");
        printf("6. Listado de miembros Agrupados por plan\n");
        printf("7. Listado de morosos\n");
        printf("0. Salir\n");
        printf("Seleccione una opcion (0-7): \n");
        accion = leerEnteroSeguro(0,7);
    do
    {
        switch(accion)
        {

        case 1:
            alta_miembro(nombreArchivo,"indice.bin",&VecIndice,sizeof(t_reg_indice),cmpIndicePorDNI);
            break;

        case 2:

            baja_miembro(nombreArchivo,"indice.bin",&VecIndice,sizeof(t_reg_indice),cmpIndicePorDNI);
            break;

        case 3:
            modificacion_miembro(nombreArchivo,"indice.bin",&VecIndice,sizeof(t_reg_indice),cmpIndicePorDNI);
            break;

        case 4:
            buscarInfoMiembro(nombreArchivo,&VecIndice,sizeof(t_reg_indice),cmpIndicePorDNI);
            break;
        case 5:
            MostrarMiembrosPorDni(nombreArchivo,&VecIndice,sizeof(t_reg_indice));
            break;
        case 6:
            agrupar(nombreArchivo,&VecIndice,sizeof(t_reg_indice),cmpPlan);
            break;
        case 7:
            mostrarListadoMorosos(nombreArchivo,&VecIndice_fecha,sizeof(t_reg_indice_fech));
            break;
        case 0:
            return 0;
            break;
        }

        puts("\nDesea hacer algo mas? [0 para salir] \n");
        printf("1. Alta\n");
        printf("2. Baja\n");
        printf("3. Modificacion\n");
        printf("4. Mostrar informacion de un miembro\n");
        printf("5. Listado de miembros ordenados por DNI\n");
        printf("6. Listado de miembros Agrupados por plan\n");
        printf("7. Listado de morosos\n");
        printf("0. Salir\n");
        accion = leerEnteroSeguro(0,7);
    }
    while(accion!=0);

    free(VecIndice.vindice);
    VecIndice.vindice = NULL;

    return OK;
}

///***************************************Nuestras funciones ANSI-C*****************************************************************
int miStrLen(const char *cad)
{
    int cant=0;
    const char *p=cad;
    while(*p!='\0')
    {
        p++;
        cant++;
    }
    return cant;
}

int esLetra(char letra)
{
    if((letra>='a'&& letra<='z') || (letra>='A' && letra<='Z'))
        return 1;
    else
        return 0;
}
int valorCad(const char *cad)
{
    const char *p=cad;
    int num=0;
    while(*p!='\0')
    {
        num+=(*cad);
        p++;
    }
    return num;
}
int miStrCmp(const char* cad1, const char* cad2)
{
    int num=0;
    while(*cad1!='\0')
    {
        num+=(*cad1);
        cad1++;
    }
    while(*cad2!='\0')
    {
        num-=(*cad2);
        cad2++;
    }
    return num;
}
int miStrCmpEspecifico(const char* cad1, const char* cad2,int cantElem)
{
    int num=0;
    const char*ini=cad1;
    const char*fin=cad1+cantElem;
    while(ini<fin)
    {
        num+=(*ini);
        ini++;
    }
    while(*cad2!='\0')
    {
        num-=(*cad2);
        cad2++;
    }
    return num;
}
int NOcurrenciaCad(const char* donde, const char *que)
{
    int cant=0;
    while(*donde!='\0')
    {
        if(*donde==*que)
        {
            if(miStrCmpEspecifico(donde,que,miStrLen(que))==0)
                cant++;
        }
        donde++;
    }
    return cant;
}

char *miStrCpy(char* donde, const char* que)
{
    while(*que)
    {
        *donde=*que;
        que++;
        donde++;
    }
    *donde='\0';
    return donde;
}
void insertarComa(char *cad)
{
    char *espacio = miStrChr(cad, ' ');
    if (espacio)
    {
        memmove(espacio + 1, espacio, miStrLen(espacio) + 1);
        *espacio = ',';
    }
}
char * miStrChr(char *cad, char letra)
{
    while(*cad!=letra)
        cad++;
    if(*cad==letra)
        return cad;
    else
        return NULL;
}
///***************************************************Funciones de validacion***************************************************************
int validarDNI(long dni)
{

    if(dni<=1000000 || dni>=100000000)
    {
        return 0;
    }

    return 1;

}

void normalizarNombre(char* cad)
{
    char* ini=cad;
    char* pos;
    int primeraPalabra=0;
    while(*cad &&!esLetra(*cad))
    {
        while(*cad!='\0')
        {
            *cad=*(cad+1);
            cad++;
        }
        cad=ini;
    }
    cad=ini;
    while(*cad)
    {
        if(*(cad)==',')
            primeraPalabra=1;
        cad++;
    }
    cad=ini;
    while(*cad)
    {
        if(esLetra(*cad))
        {
            if(*cad>='a' && *cad<='z')
            {
                *cad-=32;
                cad++;
            }
            else
                cad++;
            while(*cad && *cad!=' ')
            {
                if(*cad>='A' && *cad<='Z')
                    *cad+=32;
                cad++;
            }
            if(primeraPalabra==0)
            {
                insertarComa(cad);
                primeraPalabra=1;
                cad+=2;
            }
        }
        else
        {
            cad++;
            if(!esLetra(*cad))
            {
                pos=cad;
                while(*pos==' ')
                {
                    pos++;
                }
                miStrCpy(cad,pos);
            }
        }
    }
}
///------------------------------------------------------------FECHAS--------------------------------------------------------------------------------------
int esBisiesto(int anio)
{
    return (anio % 4 == 0 && (anio % 100 != 0 || anio % 400 == 0));
}

int esFechaValida(t_fecha f)
{
    if (f.mes < 1 || f.mes > 12)
        return 0;

    int diasMes[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

    if (f.mes == 2 && esBisiesto(f.anio))
        diasMes[2] = 29;

    if (f.dia < 1 || f.dia > diasMes[f.mes])
        return 0;

    if (f.anio < 1800 || f.anio > 2025)
        return 0;

    return 1;
}

int calculaEdad(const t_fecha fechaNac)
{
    time_t t = time(NULL);
    struct tm *hoy = localtime(&t);

    int edad = hoy->tm_year + 1900 - fechaNac.anio;

    if (fechaNac.mes > (hoy->tm_mon + 1) ||
            (fechaNac.mes == (hoy->tm_mon + 1) && fechaNac.dia > hoy->tm_mday))
    {
        edad--;
    }

    return edad;
}

///------------------------------------------------------------------------------------------------------------------------------------------
int validaFechaNac(const t_fecha FechaDeNac,const t_fecha fechaHoy)
{
    int limiteAnio = fechaHoy.anio - 10;
    if(esFechaValida(FechaDeNac)==0)
    {
        return 0;
    }
    if((FechaDeNac.anio > limiteAnio) ||
            (FechaDeNac.anio == limiteAnio && FechaDeNac.mes > fechaHoy.mes) ||
            (FechaDeNac.anio == limiteAnio && FechaDeNac.mes == fechaHoy.mes && FechaDeNac.dia > fechaHoy.dia))
        return 0;
    return 1;
}

///------------------------------------------------------------------------------------------------------------------------------------------
int validarSexo(const char sexo)
{

    if(sexo=='F' || sexo=='M' || sexo=='O')
    {

        return 1;
    }

    return 0;
}

///------------------------------------------------------------------------------------------------------------------------------------------
int validaFechaAfi(const t_fecha FechaDeNac,const t_fecha fechaHoy,const t_fecha FechaAfi)
{

    if(esFechaValida(FechaAfi)==0)
    {
        return 0;
    }
    if ((FechaAfi.anio > fechaHoy.anio) ||
            (FechaAfi.anio == fechaHoy.anio && FechaAfi.mes > fechaHoy.mes) ||
            (FechaAfi.anio == fechaHoy.anio && FechaAfi.mes == fechaHoy.mes && FechaAfi.dia > fechaHoy.dia))
        return 0;

    if ((FechaAfi.anio < FechaDeNac.anio) ||
            (FechaAfi.anio == FechaDeNac.anio && FechaAfi.mes < FechaDeNac.mes) ||
            (FechaAfi.anio == FechaDeNac.anio && FechaAfi.mes == FechaDeNac.mes && FechaAfi.dia <= FechaDeNac.dia))
        return 0;

    return 1;
}


///------------------------------------------------------------------------------------------------------------------------------------------
int validaFechaUltimaCuota(t_fecha FechaUltimaCuota, const t_fecha fechaHoy, t_fecha FechaAfi)
{

    if((FechaAfi.anio>FechaUltimaCuota.anio)||(FechaAfi.anio==FechaUltimaCuota.anio &&
            FechaUltimaCuota.mes<FechaAfi.mes)||(FechaAfi.anio==FechaUltimaCuota.anio &&
                    FechaUltimaCuota.mes==FechaAfi.mes &&
                    FechaUltimaCuota.dia<FechaAfi.dia))
        return 0;
    if((FechaUltimaCuota.anio > fechaHoy.anio) ||(FechaUltimaCuota.anio == fechaHoy.anio && FechaUltimaCuota.mes > fechaHoy.mes) ||
            (FechaUltimaCuota.anio == fechaHoy.anio && FechaUltimaCuota.mes == fechaHoy.mes && FechaUltimaCuota.dia > fechaHoy.dia))
        return 0;

    return 1;
}

///------------------------------------------------------------------------------------------------------------------------------------------
int validarEstado(const char* e)
{

    if(*e == 'A' || *e == 'B')
    {

        return 1;

    }

    return 0;

}

///------------------------------------------------------------------------------------------------------------------------------------------
int validarPlan(const char* plan)
{

    if(strcmp(plan,"BASIC")==0 || strcmp(plan,"PREMIUM")==0 || strcmp(plan,"VIP")==0 || strcmp(plan,"FAMILY")==0)
    {

        return 1;

    }

    return 0;

}

///------------------------------------------------------------------------------------------------------------------------------------------
int validarCategoria(const char* cat, t_fecha f) ///calcular edad de cada persona (Fecha actual - nacimiento)
{


    if(strcmp(cat,"MENOR") == 0 ||strcmp(cat,"ADULTO") == 0)
    {

        if(esFechaValida(f) == 1)
        {

            if(calculaEdad(f)<18 && strcmp(cat,"ADULTO")==0)
            {
                return 0;
            }
            else if(calculaEdad(f)>18 && strcmp(cat,"MENOR")==0)
            {
                return 0;
            }
            return 1;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }

    return 1;

}

///------------------------------------------------------------------------------------------------------------------------------------------
int validarFormatoEmail(char* mail)
{
    char *p = mail;
    int hayArroba = 0;
    int primeraLetra = 1;

    // Contar arrobas
    while(*p != '\0')
    {
        if(*p == '@')
        {
            hayArroba++;
            p++;
        }
        else
        {
            p++;
        }
    }

    if(hayArroba != 1)
        return 0;

    p = mail;
    primeraLetra = 1;

    while(*p != '\0')
    {
        if(primeraLetra == 1 && *p == '@')
        {
            puts("La direccion no debe empezar con arroba?");
            return 0;
        }
        else
        {
            primeraLetra = 0;
        }

        if(*p == '@')
        {
            p++; //Saltar el '@'


            if(
                strcmp(p, "yahoo.com") != 0 &&
                strcmp(p, "outlook.com") != 0 &&
                strcmp(p, "gmail.com") != 0 &&
                strcmp(p, "galleta.com") != 0
            )
            {
                return 0;
            }
            else
            {
                return 1;
            }
        }

        p++;
    }
    return 1;

}

int validarEmailTutor(t_miembro*m)
{

    if(calculaEdad(m->FechaDeNacimiento)<18 && validarFormatoEmail(m->emailTutor)!=1)
    {

        return 0;

    }

    if(calculaEdad(m->FechaDeNacimiento)>=18)  //No creo que un mayor tenga email de tutor pero si lo tuviera hay que validarlo.
    {

        if(validarFormatoEmail(m->emailTutor)==0)
        {
            return 0;

        }
        return 1;

    }

    return 1;

}

int buscarDNI(tVector* vec, long dni)
{
    const char* p= (const char*)vec->datos;
    const char* fin= p + vec->ce * vec->tam_elem;
    while(p<fin)
    {
        if(*(const long*)p==dni)
        {
            return 1;
        }
        p+=vec->tam_elem;
    }
    return 0;
}

///*************************************************Fin funciones de validacion***************************************************************


///***************************************************Funciones de archivos***************************************************************

///------------------------------------------------------------------------------------------------------------------------------------------
void eliminarFinDeLinea(char *s)   //Funcion para corregir un pequeño detale en el TXT de errores
{
    s[strcspn(s, "\r\n")] = '\0';
}

t_miembro ParseoLinea(char *cad)
{
    t_miembro variable;
    char *fragmento;

    // limpiar posibles saltos de línea
    cad[strcspn(cad, "\r\n")] = '\0';
    memset(&variable, 0, sizeof(t_miembro));
    variable.DNI = -1; // por si hay error

    // DNI
    fragmento = strtok(cad, "|");
    if (!fragmento) return variable;
    variable.DNI = atol(fragmento);

    // Nombre
    fragmento = strtok(NULL, "|");
    if (!fragmento) return variable;
    strcpy(variable.NombresyApellidos, fragmento);

    // Fecha nacimiento
    fragmento = strtok(NULL, "|");
    if (!fragmento) return variable;
    sscanf(fragmento, "%d/%d/%d",
           &variable.FechaDeNacimiento.dia,
           &variable.FechaDeNacimiento.mes,
           &variable.FechaDeNacimiento.anio);

    // Sexo
    fragmento = strtok(NULL, "|");
    if (!fragmento) return variable;
    variable.sexo = *fragmento;

    // Fecha afiliación
    fragmento = strtok(NULL, "|");
    if (!fragmento) return variable;
    sscanf(fragmento, "%d/%d/%d",
           &variable.FechaDeAfiliacion.dia,
           &variable.FechaDeAfiliacion.mes,
           &variable.FechaDeAfiliacion.anio);

    // Categoría
    fragmento = strtok(NULL, "|");
    if (!fragmento) return variable;
    strcpy(variable.categoria, fragmento);

    // Fecha última cuota
    fragmento = strtok(NULL, "|");
    if (!fragmento) return variable;
    sscanf(fragmento, "%d/%d/%d",
           &variable.FechaUltimaCuotaPaga.dia,
           &variable.FechaUltimaCuotaPaga.mes,
           &variable.FechaUltimaCuotaPaga.anio);

    // Estado
    fragmento = strtok(NULL, "|");
    if (!fragmento) return variable;
    variable.Estado = *fragmento;

    // Plan
    fragmento = strtok(NULL, "|");
    if (!fragmento) return variable;
    strcpy(variable.Plan, fragmento);

    // Email (puede no existir)
    fragmento = strtok(NULL, "|");
    if (fragmento)
        strcpy(variable.emailTutor, fragmento);
    else
        strcpy(variable.emailTutor, ""); // vacío si no hay email
    return variable;
}


///------------------------------------------------------------------------------------------------------------------------------------------
char* generaNombreArchtxt(char* nombreArch,t_fecha* fechaHoy) // Genera el nombre con la fecha de creacion
{
    char *nombreArch2=malloc(100);
    if(!nombreArch2)
    {
        return NULL;
    }
    strcpy(nombreArch2,nombreArch);

    snprintf(nombreArch2+strlen(nombreArch2), 100-strlen(nombreArch2),"-%04d-%02d-%02d.txt",fechaHoy->anio, fechaHoy->mes, fechaHoy->dia);

    return nombreArch2;

}

///------------------------------------------------------------------------------------------------------------------------------------------

char* generaNombreArchbin(char* nombreArch,t_fecha* fechaHoy)
{
    char *nombreArch2=malloc(100);
    if(!nombreArch2)
    {
        return NULL;
    }
    strcpy(nombreArch2,nombreArch);

    snprintf(nombreArch2+strlen(nombreArch2), 100-strlen(nombreArch2),
             "-%04d-%02d-%02d.bin",
             fechaHoy->anio, fechaHoy->mes, fechaHoy->dia);


    return nombreArch2;

}

//------------------------------------------------------------------------------------------------------------------------------------------------------

void copiarMiembroAError(t_error *dest, const t_miembro *src)
{
    dest->DNI = src->DNI;

    normalizarNombre(dest->NombresyApellidos);
    strcpy(dest->NombresyApellidos, src->NombresyApellidos);

    dest->FechaDeNacimiento = src->FechaDeNacimiento;
    dest->sexo = src->sexo;

    dest->FechaDeAfiliacion = src->FechaDeAfiliacion;
    strcpy(dest->categoria, src->categoria);

    dest->FechaUltimaCuotaPaga = src->FechaUltimaCuotaPaga;
    dest->Estado = src->Estado;

    strcpy(dest->Plan, src->Plan);
    strcpy(dest->emailTutor, src->emailTutor);

}

//------------------------------------------------------------------------------------------------------------------------------------------------------
void procesaArchivo(const char *nombreArchivo, const t_fecha fecha)
{
    char linea[200];

    FILE *pf = fopen(nombreArchivo, "rt");
    if (!pf)
    {
        puts("ERROR AL ABRIR ARCHIVO TEXTO");
        return;
    }

    t_fecha fechaHoy = fecha;

    char *nombreBin   = generaNombreArchbin("miembros-VC", &fechaHoy);
    FILE *pfBin = fopen(nombreBin, "wb");
    if (!pfBin)
    {
        puts("ERROR AL ABRIR BIN");
        fclose(pf);
        free(nombreBin);
        return;
    }

    char *nombreErr   = generaNombreArchtxt("error-VC", &fechaHoy);
    FILE *pfErr = fopen(nombreErr, "wt");
    if (!pfErr)
    {
        puts("ERROR AL ABRIR ERRORES");
        fclose(pf);
        fclose(pfBin);
        free(nombreBin);
        free(nombreErr);
        return;
    }
    t_miembro m;

    tVector vecDNI;
    vector_crear(&vecDNI, sizeof(long));

    while (fgets(linea, sizeof(linea), pf))
    {

        m = ParseoLinea(linea);

        if (buscarDNI(&vecDNI, m.DNI))
        {
            escribir_error(pfErr, &m, "DNI Duplicado");
            continue; /// pasamos al siguiente registro
        }

        const char* motivo = validar_miembro(&m, fechaHoy);
        if (motivo)
        {
            escribir_error(pfErr, &m, motivo);
            continue;
        }

                vector_agregar(&vecDNI, &m.DNI);
                fwrite(&m, sizeof(m), 1, pfBin);
                fflush(pfBin);

    }

    vector_destruir(&vecDNI);
    fclose(pf);
    fclose(pfBin);
    fclose(pfErr);
    free(nombreBin);
    free(nombreErr);
}


void escribir_error(FILE* pf3, const t_miembro* m, const char* motivo)
{
    t_error e;
    copiarMiembroAError(&e, m);
    strcpy(e.razonValidacion, motivo);

    fprintf(pf3, "%ld|%s|%02d/%02d/%04d|%c|%02d/%02d/%04d|%s|%02d/%02d/%04d|%c|%s|%s|%s\n",
            e.DNI,
            e.NombresyApellidos,
            e.FechaDeNacimiento.dia, e.FechaDeNacimiento.mes, e.FechaDeNacimiento.anio,
            e.sexo,
            e.FechaDeAfiliacion.dia, e.FechaDeAfiliacion.mes, e.FechaDeAfiliacion.anio,
            e.categoria,
            e.FechaUltimaCuotaPaga.dia, e.FechaUltimaCuotaPaga.mes, e.FechaUltimaCuotaPaga.anio,
            e.Estado,
            e.Plan,
            e.emailTutor,
            e.razonValidacion);
    fflush(pf3);
}

const char* validar_miembro(t_miembro* m, t_fecha hoy)
{
    if (!validarDNI(m->DNI))
        return "DNI erroneo";

    normalizarNombre(m->NombresyApellidos);

    if (!validaFechaNac(m->FechaDeNacimiento, hoy))
        return "Fecha de nacimiento erronea";

    if (!validarSexo(m->sexo))
        return "sexo erroneo";

    if (!validaFechaAfi(m->FechaDeNacimiento, hoy, m->FechaDeAfiliacion))
        return "Fecha de Afiliacion erronea";

    if (!validarCategoria(m->categoria, m->FechaDeNacimiento))
        return "Categoria erronea";

    if (!validaFechaUltimaCuota(m->FechaUltimaCuotaPaga, hoy, m->FechaDeAfiliacion))
        return "Fecha de Ultima Cuota erronea";

    if (!validarEstado(&m->Estado))
        return "Estado erroneo";

    if (!validarPlan(m->Plan))
        return "Plan erroneo";

    if (strcmp(m->categoria, "MENOR") == 0 && !validarEmailTutor(m))
        return "Email de tutor erroneo o faltante";

    return NULL; // OK
}

t_fecha obtenerFechaActual()
{
    time_t t = time(NULL);
    struct tm *hoy = localtime(&t);

    t_fecha fechaHoy;
    fechaHoy.anio = hoy->tm_year + 1900;
    fechaHoy.mes = hoy->tm_mon + 1;
    fechaHoy.dia = hoy->tm_mday;

    return fechaHoy;
}


int file_exists(const char *path)
{
    FILE *file = fopen(path, "r");
    if (file)
    {
        fclose(file);
        return 1;
    }
    else
    {
        return 0;
    }
}

int existe_algun_archivo_procesado()
{
    DIR *d = opendir(".");
    if (!d) return 0;

    struct dirent *e;
    int found = 0;

    while ((e = readdir(d)) != NULL)
    {
        if (strncmp(e->d_name, "miembros-VC-", 12) != 0)
            continue;


        int y, m, d2;
        char ext[8] = {0};

        if (sscanf(e->d_name + 12, "%4d-%2d-%2d.%7s", &y, &m, &d2, ext) == 4)
        {
            if ((strcmp(ext, "dat") == 0) || (strcmp(ext, "bin") == 0))
            {
                found = 1;
                break;
            }
        }
    }

    closedir(d);
    return found;
}

int verificarArchivoProcesado(const t_fecha fecha)
{
    char nombreArchivo[100];
    sprintf(nombreArchivo, "miembros-VC-%04d-%02d-%02d.bin",
            fecha.anio, fecha.mes, fecha.dia);

    if (!file_exists(nombreArchivo))
    {
        printf("No existe el archivo procesado para la fecha %04d-%02d-%02d.\n",
               fecha.anio, fecha.mes, fecha.dia);
        return 0;  // No existe: hay que copiar uno anterior o procesar el txt
    }

    printf("Archivo procesado encontrado: %s\n", nombreArchivo);
    return 1; // Existe, se puede usar directamente
}

int copiarArchivo(const char *origen, const char *destino)
{
    FILE *fo = fopen(origen, "rb");
    if (!fo) return 0;
    FILE *fd = fopen(destino, "wb");
    if (!fd)
    {
        fclose(fo);
        return 0;
    }

    char buf[8192];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), fo)) > 0)
        fwrite(buf, 1, n, fd);

    fclose(fo);
    fclose(fd);
    return 1;
}

int procesar_Archivo_actual()
{
    t_fecha hoy = obtenerFechaActual();
    char destino[64];

    snprintf(destino, sizeof(destino), "miembros-VC-%04d-%02d-%02d.bin", hoy.anio, hoy.mes, hoy.dia);

    DIR *d = opendir(".");
    if (!d)
    {
        puts("No se pudo abrir el directorio actual.");
        return 0;
    }

    struct dirent *e;
    char ultimo[64] = "";
    int mejorYMD = 0;
    int ymdHoy = hoy.anio * 10000 + hoy.mes * 100 + hoy.dia; //guarda toda la fecha junta por ejemplo: 20251031

    while ((e = readdir(d)) != NULL)
    {
        if (strncmp(e->d_name, "miembros-VC-", 12) != 0)
            continue;
        if (!strstr(e->d_name, ".bin"))
            continue;

        int y, m, dia;
        if (sscanf(e->d_name + 12, "%4d-%2d-%2d.bin", &y, &m, &dia) == 3)
        {
            int ymd = y * 10000 + m * 100 + dia;
            if (ymd <= ymdHoy && ymd > mejorYMD)
            {
                mejorYMD = ymd;
                strncpy(ultimo, e->d_name, sizeof(ultimo) - 1);
                ultimo[sizeof(ultimo) - 1] = '\0';
            }
        }
    }

    closedir(d);

    if (ultimo[0] == '\0')
    {
        puts("No hay ningún archivo previo para copiar.");
        return 0; // el main sabrá que debe procesar desde el .txt
    }

    printf("Copiando %s a %s\n", ultimo, destino);
    if (!copiarArchivo(ultimo, destino))
    {
        puts("Error al copiar el archivo base.");
        return 0;
    }

    puts("Archivo de hoy creado correctamente.");
    return 1;
}










///------------------------------------------------------------------------------------------------------------------------------------------
/*void imprimirMiembro(const t_miembro *m)
{
    printf("====================================\n");
    printf("DNI: %ld\n", m->DNI);
    printf("Apellido y Nombre: %s\n", m->NombresyApellidos);
    printf("Fecha de Nacimiento: %02d/%02d/%04d\n",
           m->FechaDeNacimiento.dia, m->FechaDeNacimiento.mes, m->FechaDeNacimiento.anio);
    printf("Sexo: %c\n", m->sexo);
    printf("Fecha de Afiliacion: %02d/%02d/%04d\n",
           m->FechaDeAfiliacion.dia, m->FechaDeAfiliacion.mes, m->FechaDeAfiliacion.anio);
    printf("Categoria: %s\n", m->categoria);
    printf("Fecha Ultima Cuota: %02d/%02d/%04d\n",
           m->FechaUltimaCuotaPaga.dia, m->FechaUltimaCuotaPaga.mes, m->FechaUltimaCuotaPaga.anio);
    printf("Estado: %c\n", m->Estado);
    printf("Plan: %s\n", m->Plan);
    printf("Email Tutor: %s\n", m->emailTutor);
    printf("====================================\n");
}*/


/*
void mostrarBinario(char* nom)
{
    FILE*pf=fopen(nom,"rb");

    if(!pf)
    {
        printf("Error al abrir el archivo binario\n");
        return;
    }

    t_miembro e;

    while(fread(&e,sizeof(t_miembro),1,pf))
    {
        printf("%ld|%s|%02d/%02d/%04d|%c|%02d/%02d/%04d|%s|%02d/%02d/%04d|%c|%s|%s\n",
            e.DNI,
            e.NombresyApellidos,
            e.FechaDeNacimiento.dia, e.FechaDeNacimiento.mes, e.FechaDeNacimiento.anio,
            e.sexo,
            e.FechaDeAfiliacion.dia, e.FechaDeAfiliacion.mes, e.FechaDeAfiliacion.anio,
            e.categoria,
            e.FechaUltimaCuotaPaga.dia, e.FechaUltimaCuotaPaga.mes, e.FechaUltimaCuotaPaga.anio,
            e.Estado,
            e.Plan,
            e.emailTutor);
    }

    fclose(pf);
}
*/

#include "SegundaParte.h"


int alta_miembro(const char* pathMaestro, const char* pathIndice, t_indice* indice, size_t tamanyo, int (*cmp)(const void*, const void*))
{

    t_fecha fechaHoy=obtenerFechaActual();

    t_reg_indice nuevoReg;

    printf("Ingresa DNI del nuevo miembro\n");
    scanf("%ld",&nuevoReg.dni);

    if (validarDNI(nuevoReg.dni)==0)
    {
        printf("El DNI ingresado no corresponde a un rango valido");
        return ERROR;
    }

    getchar(); // Limpiar el buffer

    if(indice_buscar(indice,&nuevoReg,indice->cantidad_elementos_actual,tamanyo,cmpIndicePorDNI)!=NO_EXISTE)
    {

        puts("El DNI ingresado ya existe\n");

        return ERROR;

    }
    //indice_insertar(indice,&nuevoReg,tamanyo,cmpIndicePorDNI);

    t_miembro miembro;

    miembro.DNI=nuevoReg.dni;

    printf("Ingrese Nombres y Apellidos: ");
    fgets(miembro.NombresyApellidos, sizeof(miembro.NombresyApellidos), stdin);
    miembro.NombresyApellidos[strcspn(miembro.NombresyApellidos, "\n")] = '\0';
    normalizarNombre(miembro.NombresyApellidos);

    printf("Ingrese Fecha de Nacimiento (dd mm aaaa): ");
    scanf("%d %d %d", &miembro.FechaDeNacimiento.dia, &miembro.FechaDeNacimiento.mes, &miembro.FechaDeNacimiento.anio);
    if(validaFechaNac(miembro.FechaDeNacimiento,fechaHoy)==0)
    {

        puts("Fecha no valida\n");
        return ERROR;

    }

    printf("Ingrese sexo (M/F): ");
    scanf(" %c", &miembro.sexo);
    if(validarSexo(miembro.sexo)==0)
    {

        puts("El sexo debe ser 'M' (Masculino), 'F' (Femenino) u 'O' (Otro)");
        return ERROR;

    }

    printf("Ingrese Fecha de Afiliacion (dd mm aaaa): ");
    scanf("%d %d %d", &miembro.FechaDeAfiliacion.dia, &miembro.FechaDeAfiliacion.mes, &miembro.FechaDeAfiliacion.anio);
    if(validaFechaAfi(miembro.FechaDeNacimiento,fechaHoy,miembro.FechaDeAfiliacion)==0)
    {

        puts("Fecha afiliacion no valida\n");
        return ERROR;

    }

    printf("Ingrese categoria: ");
    scanf("%s", miembro.categoria);
    if(validarCategoria(miembro.categoria,miembro.FechaDeNacimiento)==0)
    {

        puts("Categoria no coincide con edad\n");
        return ERROR;

    }

    printf("Ingrese Fecha de Ultima Cuota Paga (dd mm aaaa): ");
    scanf("%d %d %d", &miembro.FechaUltimaCuotaPaga.dia, &miembro.FechaUltimaCuotaPaga.mes, &miembro.FechaUltimaCuotaPaga.anio);
    if(validaFechaUltimaCuota(miembro.FechaUltimaCuotaPaga,fechaHoy,miembro.FechaDeAfiliacion)==0)
    {

        puts("Fecha no valida\n");
        return ERROR;

    }

    printf("Ingrese Estado (A/B): ");
    scanf(" %c", &miembro.Estado);
    if(validarEstado(&miembro.Estado)==0)
    {

        puts("Estado no valido\n");
        return ERROR;

    }

    printf("Ingrese Plan: ");
    scanf("%s", miembro.Plan);
    if(validarPlan(miembro.Plan)==0)
    {
        puts("Plan no valido\n");
        return ERROR;

    }
    if(!strcmp(miembro.categoria,"MENOR"))
    {
        printf("Ingrese email del tutor: ");
        scanf("%s", miembro.emailTutor);
        if(validarEmailTutor(&miembro)==0)
        {

            puts("Email no valido\n");
            return ERROR;

        }

    }

    ///Una vez ingresados los datos los cargo en el maestro

    FILE* pf1 = fopen(pathMaestro,"ab");
    if(!pf1)
    {

        puts("Error archivo maestro\n");
        return ERROR;

    }

    fwrite(&miembro,sizeof(t_miembro),1,pf1);
    fflush(pf1);

    indice_cargar(pathMaestro,indice,&nuevoReg,tamanyo,cmpIndicePorDNI);///rearmo el indice con el nuevo dni
    ///Prefiero rearmarlo porque sino tengo problemas con el numero de registro del indice. Cuando se llama a esta funcion
    ///el numero de registro vuelve a arrancar desde el cero.

    fclose(pf1);
    printf("\nAlta realizada con exito.\n");


    // Mostrar los datos ingresados (opcional)
    printf("\n--- Datos del Miembro ---\n");
    printf("DNI: %ld\n", miembro.DNI);
    printf("Nombre y Apellido: %s\n", miembro.NombresyApellidos);
    printf("Fecha de Nacimiento: %02d/%02d/%04d\n", miembro.FechaDeNacimiento.dia, miembro.FechaDeNacimiento.mes, miembro.FechaDeNacimiento.anio);
    printf("Sexo: %c\n", miembro.sexo);
    printf("Fecha de Afiliacion: %02d/%02d/%04d\n", miembro.FechaDeAfiliacion.dia, miembro.FechaDeAfiliacion.mes, miembro.FechaDeAfiliacion.anio);
    printf("Categoria: %s\n", miembro.categoria);
    printf("Fecha Ultima Cuota Paga: %02d/%02d/%04d\n", miembro.FechaUltimaCuotaPaga.dia, miembro.FechaUltimaCuotaPaga.mes, miembro.FechaUltimaCuotaPaga.anio);
    printf("Estado: %c\n", miembro.Estado);
    printf("Plan: %s\n", miembro.Plan);
    if(!strcmp(miembro.categoria,"MENOR")) printf("Email del tutor: %s\n", miembro.emailTutor);

    return 1;
}


int baja_miembro(const char* pathMaestro, const char* pathIndice, t_indice* indice, size_t tamanyo, int (*cmp)(const void*, const void*))
{

    long dniBuscado;
    printf("Ingrese el DNI del miembro a dar de baja: ");
    scanf("%ld", &dniBuscado);

    t_reg_indice regBuscado;
    regBuscado.dni = dniBuscado;

    int nro_reg = indice_buscar(indice, &regBuscado, indice->cantidad_elementos_actual, tamanyo, cmp);

    if(nro_reg==NO_EXISTE)
    {

        puts("DNI no existente\n");
        return ERROR;

    }

    FILE* pf = fopen(pathMaestro,"r+b");
    if(!pf)
    {

        puts("error maestro\n");
        return ERROR;

    }

    fseek(pf,nro_reg*sizeof(t_miembro),SEEK_SET);

    t_miembro miembro;

    fread(&miembro,sizeof(t_miembro),1,pf);

    if (miembro.Estado == 'B')
    {
        puts("El miembro ya estaba dado de baja.");
        fclose(pf);
        return ERROR;
    }

    miembro.Estado = 'B';

    fseek(pf,-((long)sizeof(t_miembro)),SEEK_CUR); //por culpa del fread anterior el puntero se encuentra apuntando al siguiente registro del archivo. Vuelvo uno atras para poder rescribirlo.
    fwrite(&miembro,sizeof(t_miembro),1,pf);
    fclose(pf);

    if (indice_eliminar(indice, &regBuscado, tamanyo, cmp) == ERROR)   //elimino el registro dado de baja del indice
    {
        puts("Error al eliminar del índice.");
        return ERROR;
    }


    indice_cargar(pathMaestro,indice,&regBuscado,tamanyo,cmpIndicePorDNI);


    puts("Baja realizada correctamente\n");


    return OK;

}

int modificacion_miembro(const char* pathMaestro, const char* pathIndice, t_indice* indice, size_t tamanyo, int (*cmp)(const void*, const void*))
{
    t_fecha fechaHoy = obtenerFechaActual();

    long dniBuscado;
    puts("Ingrese el DNI del miembro a modificar informacion\n");
    scanf("%ld",&dniBuscado);

    t_reg_indice regBuscado;
    regBuscado.dni=dniBuscado;

    int nro_reg = indice_buscar(indice, &regBuscado, indice->cantidad_elementos_actual, tamanyo, cmp);
    if (nro_reg == NO_EXISTE)
    {
        puts("DNI inexistente\n");
        return ERROR;
    }

    FILE* pf = fopen(pathMaestro,"r+b");
    if(!pf)
    {

        puts("Error maestro\n");
        return ERROR;

    }

    fseek(pf,nro_reg*sizeof(t_miembro),SEEK_SET);

    t_miembro m;
    fread(&m, sizeof(t_miembro), 1, pf);

    printf("\n--- Datos actuales ---\n");
    printf("DNI: %ld\n", m.DNI);
    printf("Apellido y Nombre: %s\n", m.NombresyApellidos);
    printf("Fecha de Nacimiento: %02d/%02d/%04d\n",m.FechaDeNacimiento.dia, m.FechaDeNacimiento.mes, m.FechaDeNacimiento.anio);
    printf("Sexo: %c\n", m.sexo);
    printf("Fecha de Afiliacion: %02d/%02d/%04d\n",m.FechaDeAfiliacion.dia, m.FechaDeAfiliacion.mes, m.FechaDeAfiliacion.anio);
    printf("Categoria: %s\n", m.categoria);
    printf("Fecha Ultima Cuota: %02d/%02d/%04d\n",m.FechaUltimaCuotaPaga.dia, m.FechaUltimaCuotaPaga.mes, m.FechaUltimaCuotaPaga.anio);
    printf("Estado: %c\n", m.Estado);
    printf("Plan: %s\n", m.Plan);
    printf("Email Tutor: %s\n", m.emailTutor);
    printf("-----------------------\n");

    printf("Que queres modificar?\n");
    printf("1. DNI\n");
    printf("2. Apellido y nombre\n");
    printf("3. Fecha de nacimiento\n");
    printf("4. Sexo\n");
    printf("5. Fecha de afiliacion\n");
    printf("6. Categoria\n");
    printf("7. Fecha de ultima cuota paga\n");
    printf("8. Plan\n");
    printf("9. Email Tutor\n");
    printf("0. Salir\n");
    int opcion;
    scanf("%d", &opcion);
    getchar(); // limpiar buffer

    switch (opcion)
    {
    case 1:
        printf("Nuevo DNI: ");
        scanf(" %ld", &m.DNI);

        if(validarDNI(m.DNI) == 0)
        {
            puts("DNI no valido\n");
            return ERROR;
        }
        break;
    case 2:
        printf("Nuevo Nombre y Apellido: ");
        fgets(m.NombresyApellidos, sizeof(m.NombresyApellidos), stdin);
        normalizarNombre(m.NombresyApellidos);
        break;
    case 3:
        printf("Nueva fecha de nacimiento: ");
        scanf("%d %d %d", &m.FechaDeNacimiento.dia, &m.FechaDeNacimiento.mes, &m.FechaDeNacimiento.anio);

        if(validaFechaNac(m.FechaDeNacimiento,fechaHoy)==0)
        {

            puts("fecha no valida\n");
            return ERROR;

        }

        break;
    case 4:
        printf("Nuevo sexo: ");
        scanf(" %c", &m.sexo);

        if(validarSexo(m.sexo)==0)
        {
            puts("El sexo debe ser 'M' (Masculino), 'F' (Femenino) u 'O' (Otro)");
            return ERROR;
        }
        break;
    case 5:
        printf("Nueva fecha de afiliacion: ");
        scanf("%d %d %d", &m.FechaDeAfiliacion.dia, &m.FechaDeAfiliacion.mes, &m.FechaDeAfiliacion.anio);
        if(validaFechaAfi(m.FechaDeNacimiento,fechaHoy,m.FechaDeAfiliacion)==0)
        {
            puts("Fecha afiliacion no valida\n");
            return ERROR;
        }
        break;
    case 6:
        printf("Nueva categoría: ");
        scanf("%s", m.categoria);
        if(validarCategoria(m.categoria,m.FechaDeNacimiento)==0)
        {
            puts("Categoria no coincide con edad\n");
            return ERROR;
        }
        break;
    case 7:
        printf("Actualizar fecha de ultima cuota paga: ");
        scanf("%d %d %d", &m.FechaUltimaCuotaPaga.dia, &m.FechaUltimaCuotaPaga.mes, &m.FechaUltimaCuotaPaga.anio);

        if(validaFechaUltimaCuota(m.FechaUltimaCuotaPaga,fechaHoy,m.FechaDeAfiliacion)==0)
        {
            puts("Fecha no valida\n");
            return ERROR;
        }
        break;

    case 8:
        printf("Nuevo Plan: ");
        scanf("%s",m.Plan);

        if(validarPlan(m.Plan)==0)
        {

            puts("Plan no valido\n");
            return ERROR;

        }

        break;
    case 9:
        printf("Nuevo Email: ");
        scanf("%s", m.emailTutor);

        if(validarEmailTutor(&m)==0)
        {

            puts("Email no valido\n");
            return ERROR;

        }

        break;
    case 0:
        puts("Operación cancelada.\n");
        fclose(pf);
        return ERROR;

    default:
        puts("Operación cancelada.\n");
        fclose(pf);
        return ERROR;

    }

    ///sobreescribo el maestro
    fseek(pf, -((long)sizeof(t_miembro)), SEEK_CUR);
    fwrite(&m, sizeof(t_miembro), 1, pf);

    fclose(pf);

    if (opcion == 1)  // opción 1 es “cambiar DNI”
    {
        indice_cargar(pathMaestro, indice, NULL, tamanyo, cmp);
    }

    puts("Registro sobreescrito correctamente");

    return 1;

}

int buscarInfoMiembro(const char* pathMaestro, t_indice* indice, size_t tamanyo, int (*cmp)(const void*, const void*))
{

    long dniBuscado;
    puts("Ingrese el DNI del miembro a cuya informacion se quiera buscar\n");
    scanf("%ld",&dniBuscado);

    t_reg_indice regBuscado;
    regBuscado.dni=dniBuscado;

    int nro_reg = indice_buscar(indice, &regBuscado, indice->cantidad_elementos_actual, tamanyo, cmp);
    if (nro_reg == NO_EXISTE)
    {
        puts("DNI inexistente\n");
        return ERROR;
    }

    FILE* pf = fopen(pathMaestro,"rb");
    if(!pf)
    {

        puts("Error maestro\n");
        return ERROR;

    }

    fseek(pf,nro_reg*sizeof(t_miembro),SEEK_SET);

    t_miembro m;
    fread(&m, sizeof(t_miembro), 1, pf);

    printf("====================================\n");
    printf("DNI: %ld\n", m.DNI);
    printf("Apellido y Nombre: %s\n", m.NombresyApellidos);
    printf("Fecha de Nacimiento: %02d/%02d/%04d\n",
           m.FechaDeNacimiento.dia, m.FechaDeNacimiento.mes, m.FechaDeNacimiento.anio);
    printf("Sexo: %c\n", m.sexo);
    printf("Fecha de Afiliacion: %02d/%02d/%04d\n",
           m.FechaDeAfiliacion.dia, m.FechaDeAfiliacion.mes, m.FechaDeAfiliacion.anio);
    printf("Categoria: %s\n", m.categoria);
    printf("Fecha Ultima Cuota: %02d/%02d/%04d\n",
           m.FechaUltimaCuotaPaga.dia, m.FechaUltimaCuotaPaga.mes, m.FechaUltimaCuotaPaga.anio);
    printf("Estado: %c\n", m.Estado);
    printf("Plan: %s\n", m.Plan);
    printf("Email Tutor: %s\n", m.emailTutor);
    printf("====================================\n");



    fclose(pf);

    return 1;

}

int MostrarMiembrosPorDni(const char* pathMaestro, const t_indice* indice, size_t tamanyo)
{

    FILE* pf = fopen(pathMaestro,"rb");
    if(!pf)
    {

        printf("Error maestro\n");
        return ERROR;

    }



    const char* inicio = (const char*)indice->vindice;  // comienzo del vector del índice
    const char* fin = inicio + indice->cantidad_elementos_actual * tamanyo;

    t_miembro m;



    while(inicio<fin)
    {

        t_reg_indice* regIndice = (t_reg_indice*)inicio;

        fseek(pf,regIndice->nro_reg*sizeof(t_miembro),SEEK_SET);

        fread(&m,sizeof(t_miembro),1,pf);

        printf("%ld|%s|%02d/%02d/%04d|%c|%02d/%02d/%04d|%s|%02d/%02d/%04d|%c|%s|%s\n",
               m.DNI,
               m.NombresyApellidos,
               m.FechaDeNacimiento.dia, m.FechaDeNacimiento.mes, m.FechaDeNacimiento.anio,
               m.sexo,
               m.FechaDeAfiliacion.dia, m.FechaDeAfiliacion.mes, m.FechaDeAfiliacion.anio,
               m.categoria,
               m.FechaUltimaCuotaPaga.dia, m.FechaUltimaCuotaPaga.mes, m.FechaUltimaCuotaPaga.anio,
               m.Estado,
               m.Plan,
               m.emailTutor
              );

        inicio+=tamanyo;

    }

    fclose(pf);
    return 1;


}

int agrupar(const char* pathMaestro,const t_indice* indice,size_t tamanyo,int (*cmp)(const void*a,const void*b))
{

    FILE* pf = fopen(pathMaestro,"rb");
    if(!pf)
    {

        puts("Error maestro\n");
        return ERROR;

    }

    int cantElementos = indice->cantidad_elementos_actual;

    t_miembro* miembroDinamico = (t_miembro*)malloc(cantElementos*sizeof(t_miembro));///aca voy a guardar todos los miembros que coincidan con el dni del indice, es decir, los miembros activos.
    if(!miembroDinamico)
    {

        puts("Error memoria dinamica\n");
        return ERROR;

    }
    t_miembro* m = miembroDinamico;

    char* inicio = (char*)indice->vindice;
    char* fin = inicio+(cantElementos*tamanyo);
    t_reg_indice* regMiembro = (t_reg_indice*)inicio;


    while(inicio<fin)
    {

        regMiembro = (t_reg_indice*)inicio;
        fseek(pf,(long)(regMiembro->nro_reg*sizeof(t_miembro)),SEEK_SET);
        fread(m,sizeof(t_miembro),1,pf);
        inicio+=tamanyo;
        m++;

    }

    m = miembroDinamico; //lo llevo al puntero al inicio del dinamico

    qsort(m,cantElementos,sizeof(t_miembro),cmp);

    int i = 0;

    while(i<cantElementos)
    {

        printf("%ld|%s|%02d/%02d/%04d|%c|%02d/%02d/%04d|%s|%02d/%02d/%04d|%c|%s|%s\n",
               m->DNI,
               m->NombresyApellidos,
               m->FechaDeNacimiento.dia, m->FechaDeNacimiento.mes, m->FechaDeNacimiento.anio,
               m->sexo,
               m->FechaDeAfiliacion.dia, m->FechaDeAfiliacion.mes, m->FechaDeAfiliacion.anio,
               m->categoria,
               m->FechaUltimaCuotaPaga.dia, m->FechaUltimaCuotaPaga.mes, m->FechaUltimaCuotaPaga.anio,
               m->Estado,
               m->Plan,
               m->emailTutor
              );

        i++;
        m++;

    }

    fclose(pf);
    free(miembroDinamico);

    return OK;

}


int mostrarListadoMorosos(const char* pathMaestro, const t_indice* indice, size_t tamanyo)
{
    FILE* pf = fopen(pathMaestro,"rb");
    if(!pf)
    {
        printf("Error maestro\n");
        return ERROR;
    }

    const char* inicio = (const char*)indice->vindice;  // comienzo del vector del  ndice
    const char* fin = inicio + indice->cantidad_elementos_actual * tamanyo;

    t_miembro m;

    printf("DNI\t APELLIDO y NOMBRE \tFECHA_NACIMIENTO SEXO \t FECHA_AFILIACION\tCATEGORIA\tFECHA_ULTIMA_CUOTA_PAGA \t ESTADO \tPLAN \t EMAIL TUTOR\n");


    while(inicio<fin)
    {

        t_reg_indice_fech* regIndice = (t_reg_indice_fech*)inicio;

        fseek(pf,regIndice->nro_reg*sizeof(t_miembro),SEEK_SET);

        fread(&m,sizeof(t_miembro),1,pf);


        printf("%-10ld %-20s %02d/%02d/%4d %6c\t %02d/%02d/%4d \t\t%-15s %02d/%02d/%4d %15c \t\t%-15s \t%-15s\n",
               m.DNI,
               m.NombresyApellidos,
               m.FechaDeNacimiento.dia, m.FechaDeNacimiento.mes, m.FechaDeNacimiento.anio,
               m.sexo,
               m.FechaDeAfiliacion.dia, m.FechaDeAfiliacion.mes, m.FechaDeAfiliacion.anio,
               m.categoria,
               m.FechaUltimaCuotaPaga.dia, m.FechaUltimaCuotaPaga.mes, m.FechaUltimaCuotaPaga.anio,
               m.Estado,
               m.Plan,
               m.emailTutor
              );

        inicio+=tamanyo;

    }

    fclose(pf);
    return 1;

}


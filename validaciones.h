#ifndef VALIDACIONES_H_INCLUDED
#define VALIDACIONES_H_INCLUDED

#include "validaciones.h"
#include "TDA_Vec.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <dirent.h>

typedef struct{

    int dia;
    int mes;
    int anio;

}t_fecha;

typedef struct{

    long DNI;
    char NombresyApellidos[61];
    t_fecha FechaDeNacimiento;
    char sexo;
    t_fecha FechaDeAfiliacion;
    char categoria[11];
    t_fecha FechaUltimaCuotaPaga;
    char Estado;
    char Plan[11];
    char emailTutor[31];

}t_miembro;

typedef struct {
    long DNI;
    char NombresyApellidos[61];
    t_fecha FechaDeNacimiento;
    char sexo;
    t_fecha FechaDeAfiliacion;
    char categoria[11];
    t_fecha FechaUltimaCuotaPaga;
    char Estado;
    char Plan[11];
    char emailTutor[31];
    char razonValidacion[100];

}t_error;

int manejoInicialArchivos();
int eleccionOpciones();

///***************************************Nuestras funciones ANSI-C*****************************************************************
int miStrLen(const char *cad);
int esLetra(char letra);
int valorCad(const char *cad);
int miStrCmp(const char* cad1, const char* cad2);
int miStrCmpEspecifico(const char* cad1, const char* cad2,int cantElem);
int NOcurrenciaCad(const char* donde, const char *que);
char *miStrCpy(char* donde, const char* que);
char *miStrChr(char *cad, char letra);
void insertarComa(char *cad);


///****************************************Funciones de validacion********************************************************************
int validarDNI(long dni);
void normalizarNombre(char* cad);
//--------------Fechas------------------------------
int esFechaValida(t_fecha f);
int esBisiesto(int a);
int calculaEdad(const t_fecha fechaNac);
//--------------------------------------------------
int validaFechaNac(const t_fecha FechaDeNac,const t_fecha fechaHoy);
int validarSexo(const char sexo);
int validaFechaAfi(const t_fecha FechaDeNac,const t_fecha fechaHoy,const t_fecha FechaAfi);
int validarCategoria(const char* cat,t_fecha f);
int validaFechaUltimaCuota(t_fecha FechaUltimaCuota, const t_fecha fechaHoy, t_fecha FechaAfi);
int validarEstado(const char* e);
int validarPlan(const char* plan);
int validarFormatoEmail(char* mail);
int validarEmailTutor(t_miembro*);
int buscarDNI(tVector* vec, long dni);


///***************************************************Funciones de archivos***************************************************************
void eliminarFinDeLinea(char *s);
t_miembro ParseoLinea(char *cad);
char* generaNombreArchtxt(char* nombreArch,t_fecha* fechaHoy);
char* generaNombreArchbin(char* nombreArch,t_fecha* fechaHoy);
void copiarMiembroAError(t_error *dest, const t_miembro *src);
void procesaArchivo(const char *nombreArchivo,const t_fecha fecha);
void escribir_error(FILE* pf3, const t_miembro* m, const char* motivo);
const char* validar_miembro(t_miembro* m, t_fecha hoy);
t_fecha obtenerFechaActual();
int file_exists(const char *path);
int existe_algun_archivo_procesado();
int verificarArchivoProcesado(const t_fecha fecha);
int copiarArchivo(const char *origen, const char *destino);
int procesar_Archivo_actual();
#endif // VALIDACIONES_H_INCLUDED

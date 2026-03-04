# 🎬 Cinefilia — Sistema de Gestión de Socios

**Trabajo Práctico Integrador — Tópicos de Programación**  
Universidad Nacional de La Matanza · 2025

---

## 📋 Descripción

Sistema de gestión de socios para un club de cinéfilos, desarrollado en **ANSI C**. Permite administrar el ciclo de vida completo de los miembros: validación de datos de ingreso, altas, bajas, modificaciones, búsquedas y generación de reportes, utilizando archivos binarios con índices para un acceso eficiente.

---

## ⚙️ Funcionalidades

- **Procesamiento inicial de archivos**: carga y valida los datos del archivo de miembros (`.txt`), separando registros válidos de erróneos.
- **Validación exhaustiva de datos**: DNI, nombre, fechas (nacimiento, afiliación, última cuota), sexo, categoría, estado, plan y email del tutor.
- **ABM de socios**: alta, baja y modificación de miembros sobre archivo maestro binario.
- **Búsqueda por DNI**: acceso directo mediante índice ordenado.
- **Listado por DNI**: muestra todos los socios ordenados.
- **Agrupamiento**: organiza miembros según criterios definidos.
- **Reporte de morosos**: lista socios con cuotas vencidas.
- **Índices binarios**: mantenimiento de índices por DNI y por fecha para acceso optimizado.

---

## 📁 Estructura del proyecto

```
Cinefilia/
├── main.c              # Punto de entrada
├── validaciones.c      # Validaciones y procesamiento inicial de archivos
├── validaciones.h      # Estructuras t_miembro, t_error, t_fecha y prototipos
├── SegundaParte.c      # ABM, búsquedas, listados y reportes
├── SegundaParte.h      # Prototipos de la segunda parte
├── indice.c            # Manejo del índice binario
├── indice.h            # Estructura t_indice y prototipos
├── TDA_Vec.c           # TDA Vector genérico
├── TDA_Vec.h           # Definición del TDA Vector
├── miembros.txt        # Archivo de datos de prueba
└── Cinefilia.cbp       # Proyecto Code::Blocks
```

---

## 🗂️ Estructura del socio (`t_miembro`)

| Campo               | Tipo       | Descripción                              |
|---------------------|------------|------------------------------------------|
| DNI                 | `long`     | Documento Nacional de Identidad          |
| NombresyApellidos   | `char[61]` | Nombre completo                          |
| FechaDeNacimiento   | `t_fecha`  | Día, mes y año                           |
| sexo                | `char`     | `M` o `F`                               |
| FechaDeAfiliacion   | `t_fecha`  | Fecha de ingreso al club                 |
| categoria           | `char[11]` | `MENOR` o `ADULTO`                       |
| FechaUltimaCuotaPaga| `t_fecha`  | Última cuota abonada                     |
| Estado              | `char`     | `A` (activo) o `B` (baja)               |
| Plan                | `char[11]` | `BASIC`, `PREMIUM`, `VIP` o `FAMILY`    |
| emailTutor          | `char[31]` | Solo requerido para menores              |

---

## 🚀 Compilación y ejecución

### Requisitos
- Compilador GCC (o cualquier compilador ANSI C compatible)

### Compilar
```bash
gcc main.c validaciones.c SegundaParte.c indice.c TDA_Vec.c -o cinefilia
```

### Ejecutar
```bash
./cinefilia
```

> ⚠️ El archivo `miembros.txt` debe estar en el mismo directorio que el ejecutable para el procesamiento inicial.

---

## 🧠 Detalles técnicos

- **Archivos binarios con índice**: los socios se almacenan en un archivo maestro binario; un índice paralelo permite búsquedas en O(log n) mediante búsqueda binaria.
- **TDA Vector genérico**: implementación propia con punteros `void*` para manejo flexible de colecciones.
- **Funciones de string propias**: `miStrLen`, `miStrCmp`, `miStrCpy`, `miStrChr` y otras, sin depender de `<string.h>` donde fue posible.
- **Validación de fechas**: incluye detección de años bisiestos y cálculo de edad.

---

## 📌 Restricciones y criterios de diseño

- Desarrollado en **ANSI C** puro (compatibilidad multiplataforma)
- 0 errores, 0 warnings
- Variables declaradas al inicio del bloque, sin VLA
- Sin acceso a memoria no asignada
- Recorridos de archivos mínimos

---

## 📄 Licencia

Proyecto académico — UNLaM 2025

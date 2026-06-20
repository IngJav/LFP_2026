# Práctica Única - Sistema de Análisis de Rendimiento Académico

<p align="center">
  <img src="/Practica1/docs/img/logo.png" alt="Logo USAC" width="140">
</p>

<p align="center">
  <strong>Lenguajes Formales y de Programación</strong><br>
  Universidad de San Carlos de Guatemala<br>
  Facultad de Ingeniería - Ingeniería en Ciencias y Sistemas
</p>

---

## Información del proyecto

| Dato | Descripción |
|---|---|
| Proyecto | Práctica Única |
| Nombre | Sistema de Análisis de Rendimiento Académico |
| Lenguaje | C++17 |
| Tipo de aplicación | Aplicación de consola |
| Entrada | Archivos `.lfp` |
| Salidas | Reportes HTML |
| Compilador recomendado | g++ / MinGW |
| Entornos compatibles | VS Code, Code::Blocks, CLion |
| Plataforma | Windows / Linux |

---

## Descripción general

**Sistema de Análisis de Rendimiento Académico** es una aplicación de consola desarrollada en **C++17**, cuyo objetivo es cargar, procesar y analizar archivos con extensión `.lfp` relacionados con información académica de estudiantes, cursos y notas.

El sistema modela entidades académicas principales como `Estudiante`, `Curso` y `Nota`. A partir de los datos cargados, la aplicación genera reportes estadísticos en formato HTML, permitiendo visualizar información sobre rendimiento estudiantil, estadísticas por curso, distribución de calificaciones, mejores estudiantes y cursos con mayor índice de reprobación.

La aplicación implementa un flujo modular basado en separación de responsabilidades. La clase `Sistema` centraliza la lógica principal, mientras que los archivos de carga procesan la información de estudiantes, cursos y notas.

---

## Objetivo del proyecto

Desarrollar una herramienta de consola capaz de cargar archivos `.lfp`, procesar información académica y generar reportes HTML que permitan analizar el rendimiento de estudiantes y cursos.

El sistema permite generar como resultado:

- Carga de estudiantes.
- Carga de cursos.
- Carga de notas.
- Reporte de estadísticas por curso.
- Reporte de rendimiento por estudiante.
- Reporte Top 10 de mejores estudiantes.
- Reporte de cursos con mayor reprobación.
- Reporte de distribución completa de notas.
- Análisis académico por carrera.

---

## Tecnologías utilizadas

| Tecnología | Uso |
|---|---|
| C++17 | Lenguaje principal del proyecto |
| g++ | Compilador recomendado para generar el ejecutable |
| STL | Manejo de vectores, mapas, algoritmos y archivos |
| `fstream` | Lectura de archivos `.lfp` |
| `vector` | Almacenamiento dinámico de estudiantes, cursos y notas |
| `map` | Agrupación y análisis de información |
| HTML + CSS | Generación de reportes visuales |
| Consola | Interacción principal con el usuario |

---

## Estructura del proyecto

```txt
LFP_A_1S2026/
├── Practica1/
│   ├── CargarC.cpp
│   ├── CargarE.cpp
│   ├── CargarN.cpp
│   ├── Curso.h
│   ├── Estudiante.h
│   ├── Menu.cpp
│   ├── Nota.h
│   ├── Sistema.cpp
│   ├── Sistema.h
│   ├── Archivos/
│   │   ├── cursos.lfp
│   │   ├── estudiantes.lfp
│   │   └── notas.lfp
│   ├── Reporte_Cursos_Mayor_Reprobacion.html
│   ├── Reporte_Distribucion_Completa.html
│   ├── Reporte_Estadisticas_Por_Curso.html
│   ├── Reporte_Rendimiento_Estudiantes.html
│   └── Reporte_Top10_Mejores_Estudiantes.html
├── Documentación/
│   └── ...
└── README.md
```

---

## Componentes principales

| Archivo / Clase | Responsabilidad |
|---|---|
| `Menu.cpp` | Contiene el menú principal de la aplicación y controla la interacción con el usuario |
| `Sistema.h` | Define la estructura principal del sistema y sus métodos |
| `Sistema.cpp` | Implementa la lógica central para cargar datos, procesarlos y generar reportes |
| `CargarE.cpp` | Procesa el archivo de estudiantes |
| `CargarC.cpp` | Procesa el archivo de cursos |
| `CargarN.cpp` | Procesa el archivo de notas |
| `Estudiante.h` | Define el modelo de datos para los estudiantes |
| `Curso.h` | Define el modelo de datos para los cursos |
| `Nota.h` | Define el modelo de datos para las notas |
| `Archivos/` | Carpeta que almacena los archivos `.lfp` de entrada |
| `Reportes HTML` | Archivos generados con los resultados del análisis académico |

---

## Flujo general del sistema

```txt
Archivos .lfp
   ↓
Carga de estudiantes, cursos y notas
   ↓
Sistema
   ↓
Procesamiento de información académica
   ↓
Cálculo de estadísticas
   ↓
Generación de reportes HTML
```

---

## Archivos de entrada

El sistema utiliza archivos con extensión `.lfp`, ubicados dentro de la carpeta `Practica1/Archivos`.

Los archivos principales son:

| Archivo | Descripción |
|---|---|
| `estudiantes.lfp` | Contiene la información de los estudiantes |
| `cursos.lfp` | Contiene la información de los cursos |
| `notas.lfp` | Contiene las notas asociadas a estudiantes y cursos |

Estos archivos deben cargarse desde el menú principal para que el sistema pueda generar los reportes correctamente.

---

## Interfaz del sistema

La aplicación cuenta con una interfaz de consola interactiva que permite seleccionar opciones mediante un menú estructurado.

El menú principal permite:

```txt
1. Cargar estudiantes
2. Cargar cursos
3. Cargar notas
4. Generar estadísticas por curso
5. Generar rendimiento por estudiante
6. Generar Top 10 mejores estudiantes
7. Generar cursos con mayor reprobación
8. Generar análisis académico por carrera
9. Salir del sistema
```

El programa valida la entrada del usuario para evitar errores al ingresar opciones inválidas.

---

## Reportes generados

Cuando los datos han sido cargados correctamente, la aplicación puede generar los siguientes reportes en formato HTML:

| Archivo | Descripción |
|---|---|
| `Reporte_Estadisticas_Por_Curso.html` | Muestra estadísticas detalladas de cada curso, como promedio, nota máxima y nota mínima |
| `Reporte_Rendimiento_Estudiantes.html` | Presenta el rendimiento académico individual de cada estudiante |
| `Reporte_Top10_Mejores_Estudiantes.html` | Lista los diez estudiantes con mejor rendimiento general |
| `Reporte_Cursos_Mayor_Reprobacion.html` | Muestra los cursos con mayor porcentaje de estudiantes reprobados |
| `Reporte_Distribucion_Completa.html` | Presenta la distribución completa de calificaciones por curso |

Los reportes se generan dentro de la carpeta `Practica1`.

---

## Conocimientos aplicados

El proyecto aplica distintos conceptos de programación y procesamiento de datos:

- Programación Orientada a Objetos en C++.
- Arquitectura modular basada en separación de responsabilidades.
- Manejo de archivos.
- Uso de clases y estructuras.
- Uso de la STL.
- Uso de `vector`, `map`, `algorithm` y `fstream`.
- Búsqueda, agrupación y ordenamiento de datos.
- Cálculo de estadísticas académicas.
- Generación dinámica de reportes HTML.
- Validación de entradas desde consola.
- Manejo de errores durante la ejecución.

---

## Requisitos previos

Antes de compilar el proyecto, se recomienda tener instalado:

- Compilador compatible con C++17.
- g++ mediante MinGW, MSVC o Clang.
- Un editor o IDE compatible, como VS Code, Code::Blocks o CLion.
- Navegador web para abrir los reportes HTML.

Para verificar g++:

```bash
g++ --version
```

---

## Compilación con g++

Desde una terminal en la carpeta raíz `LFP_A_1S2026`, ejecutar:

```bash
g++ Practica1/Menu.cpp Practica1/Sistema.cpp Practica1/CargarE.cpp Practica1/CargarN.cpp Practica1/CargarC.cpp -o Practica1/Menu.exe
```

Luego ejecutar el binario generado.

---

## Ejecución del programa

Después de compilar el proyecto, abrir la carpeta:

```txt
LFP_A_1S2026/Practica1
```

Ejecutar el archivo:

```txt
Menu.exe
```

También se puede ejecutar desde la terminal:

```bash
Practica1/Menu.exe
```

En Linux o Mac, el ejecutable puede generarse sin extensión `.exe`:

```bash
g++ Practica1/Menu.cpp Practica1/Sistema.cpp Practica1/CargarE.cpp Practica1/CargarN.cpp Practica1/CargarC.cpp -o Practica1/Menu
./Practica1/Menu
```

---

## Uso de la aplicación

1. Ejecutar el programa.
2. Seleccionar la opción para cargar estudiantes.
3. Seleccionar la opción para cargar cursos.
4. Seleccionar la opción para cargar notas.
5. Generar los reportes requeridos.
6. Abrir los archivos HTML generados en la carpeta `Practica1`.

Se recomienda cargar primero estudiantes, luego cursos y finalmente notas, para que los reportes puedan generarse correctamente.

---

## Salidas esperadas

Al ejecutar correctamente el programa y generar reportes, se obtienen archivos HTML como los siguientes:

```txt
Reporte_Cursos_Mayor_Reprobacion.html
Reporte_Distribucion_Completa.html
Reporte_Estadisticas_Por_Curso.html
Reporte_Rendimiento_Estudiantes.html
Reporte_Top10_Mejores_Estudiantes.html
```

Al abrir estos archivos en un navegador, se visualiza la información académica procesada por el sistema.

---

## Notas importantes

- Los archivos `.lfp` deben estar dentro de la carpeta `Practica1/Archivos`.
- Se recomienda cargar los datos en el siguiente orden: estudiantes, cursos y notas.
- Los reportes se generan en formato HTML.
- Los reportes se guardan en la carpeta `Practica1`.
- El sistema trabaja mediante consola.
- Si se modifica el código fuente, es necesario compilar nuevamente.
- El archivo ejecutable principal es `Menu.exe`.
- El proyecto utiliza estructuras propias de C++ y herramientas de la STL.
- Los reportes pueden abrirse desde cualquier navegador web.

---

## Solución de problemas

Si el programa no compila correctamente, verificar que el compilador esté instalado y disponible en el `PATH`.

Para comprobarlo:

```bash
g++ --version
```

Si el comando no es reconocido, instalar MinGW o configurar correctamente las variables de entorno.

Si se realiza alguna modificación al código y se presenta un error de compilación, volver a ejecutar:

```bash
g++ Practica1/Menu.cpp Practica1/Sistema.cpp Practica1/CargarE.cpp Practica1/CargarN.cpp Practica1/CargarC.cpp -o Practica1/Menu.exe
```

Si los reportes no aparecen:

1. Verificar que estudiantes, cursos y notas hayan sido cargados correctamente.
2. Revisar que los archivos `.lfp` estén dentro de `Practica1/Archivos`.
3. Confirmar que el programa tenga permisos para escribir archivos en la carpeta `Practica1`.
4. Ejecutar nuevamente la opción de generación de reportes.

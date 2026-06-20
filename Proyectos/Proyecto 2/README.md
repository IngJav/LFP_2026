# Proyecto 2 - TaskScript Analyzer

<p align="center">
  <img src="/TaskScript_Qt_Project/docs/img/logo.png" alt="logo" width="140">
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
| Proyecto | Proyecto 2 |
| Nombre | TaskScript Analyzer |
| Lenguaje | C++17 |
| Interfaz gráfica | Qt Widgets / Qt Creator |
| Tipo de aplicación | Aplicación de escritorio |
| Entrada | Archivos `.task` |
| Salidas | Reportes HTML, tabla de tokens, tabla de errores y árbol de derivación |
| Herramienta adicional | Graphviz |

---

## Descripción general

**TaskScript Analyzer** es una aplicación de escritorio desarrollada en **C++17 con Qt**, cuyo objetivo es analizar archivos con extensión `.task` escritos bajo el lenguaje **TaskScript**.

El lenguaje TaskScript permite representar tableros tipo Kanban mediante una estructura textual. Cada archivo contiene un tablero principal, tres columnas permitidas y tareas con atributos como prioridad, responsable y fecha límite.

La aplicación implementa dos fases principales del análisis de lenguajes:

1. **Análisis léxico**, mediante un Autómata Finito Determinista implementado manualmente.
2. **Análisis sintáctico**, mediante un parser descendente recursivo basado en una Gramática Libre de Contexto.

Además, el sistema genera reportes HTML y un árbol de derivación en formato Graphviz.

---

## Objetivo del proyecto

Desarrollar una herramienta gráfica capaz de cargar, analizar y validar archivos `.task`, generando como resultado:

- Tabla de tokens.
- Tabla de errores léxicos y sintácticos.
- Reporte visual del tablero Kanban.
- Reporte de carga por responsable.
- Reporte resumen del tablero.
- Archivo `arbol.dot`.
- Imagen `arbol.png` del árbol de derivación, si Graphviz está configurado correctamente.

---

## Tecnologías utilizadas

| Tecnología | Uso |
|---|---|
| C++17 | Lenguaje principal del proyecto |
| Qt Creator | Entorno de desarrollo |
| Qt Widgets | Construcción de la interfaz gráfica |
| CMake | Sistema de construcción |
| Graphviz | Generación visual del árbol de derivación |
| HTML + CSS | Reportes generados por la aplicación |

---

## Estructura del proyecto

```txt
Proyecto2/
├── src/
│   ├── main.cpp
│   ├── MainWindow.h
│   ├── MainWindow.cpp
│   ├── Token.h
│   ├── Token.cpp
│   ├── ErrorManager.h
│   ├── ErrorManager.cpp
│   ├── LexicalAnalyzer.h
│   ├── LexicalAnalyzer.cpp
│   ├── SyntaxAnalyzer.h
│   ├── SyntaxAnalyzer.cpp
│   ├── ReportGenerator.h
│   ├── ReportGenerator.cpp
│   ├── TaskModel.h
│   └── DerivationNode.h
├── docs/
│   ├── img/
│   │   └── logo.png
│   ├── Manual_Tecnico.pdf
│   └── Manual_Usuario.pdf
├── examples/
├── tests/
├── CMakeLists.txt
├── README.md
└── .gitignore
```

---

## Componentes principales

| Clase | Responsabilidad |
|---|---|
| `Token` | Representa cada unidad léxica reconocida por el analizador |
| `ErrorManager` | Administra errores léxicos y sintácticos |
| `LexicalAnalyzer` | Implementa el AFD manual para generar tokens |
| `SyntaxAnalyzer` | Implementa el parser descendente recursivo |
| `TaskModel` | Define el modelo interno del tablero Kanban |
| `DerivationNode` | Representa los nodos del árbol de derivación |
| `ReportGenerator` | Genera reportes HTML y archivo DOT |
| `MainWindow` | Integra la interfaz gráfica y el flujo de análisis |

---

## Lenguaje TaskScript

El lenguaje TaskScript permite definir tableros Kanban con la siguiente estructura:

```task
TABLERO "Nombre del Tablero" {
    COLUMNA "Por Hacer" {
        tarea: "Nombre de tarea" [prioridad: ALTA, responsable: "Ana", fecha_limite: 2026-05-01],
    };

    COLUMNA "En Progreso" {
        tarea: "Otra tarea" [prioridad: MEDIA, responsable: "Carlos", fecha_limite: 2026-05-03],
    };

    COLUMNA "Completado" {
        tarea: "Tarea finalizada" [prioridad: BAJA, responsable: "Jorge", fecha_limite: 2026-04-28],
    };
};
```

## Prioridades permitidas

| Prioridad | Color en reporte |
|---|---|
| `ALTA` | Rojo |
| `MEDIA` | Amarillo |
| `BAJA` | Verde |

---

## Gramática Libre de Contexto

```bnf
<programa> ::= TABLERO CADENA "{" <columnas> "}" ";"

<columnas> ::= <columna> <columnas>
             | <columna>

<columna> ::= COLUMNA CADENA "{" <tareas> "}" ";"

<tareas> ::= <tarea> "," <tareas>
           | <tarea> ","
           | <tarea>

<tarea> ::= tarea ":" CADENA "[" <atributos> "]"

<atributos> ::= <atributo> "," <atributos>
              | <atributo> ","
              | <atributo>

<atributo> ::= prioridad ":" <prioridad>
             | responsable ":" CADENA
             | fecha_limite ":" FECHA

<prioridad> ::= ALTA
              | MEDIA
              | BAJA
```

---

## Análisis léxico

El analizador léxico está implementado en la clase `LexicalAnalyzer`.

Este componente recorre el archivo carácter por carácter utilizando un **Autómata Finito Determinista manual**. El lexer reconoce palabras reservadas, cadenas, fechas, enteros, símbolos estructurales y errores léxicos.

No se utiliza `std::regex`, ya que el reconocimiento se realiza mediante estados explícitos y clases de entrada.

---

## Análisis sintáctico

El parser está implementado en la clase `SyntaxAnalyzer`.

Este componente recibe el vector de tokens generado por el lexer y valida la estructura del archivo `.task` según la Gramática Libre de Contexto.

| Producción | Método |
|---|---|
| `<programa>` | `parseProgram()` |
| `<columna>` | `parseColumn()` |
| `<tarea>` | `parseTask()` |
| `<atributos>` | `parseAttributes()` |
| `<atributo>` | `parseAttribute()` |

---

## Recuperación de errores

El sistema no se detiene al encontrar el primer error. En su lugar, acumula errores mediante la clase `ErrorManager`.

La estrategia de recuperación incluye:

- Saltar tokens `UNKNOWN` generados por errores léxicos.
- Usar tokens de sincronización como `}`, `]`, `;`, `,` y `EOF`.
- Evitar consumir tokens importantes como `COLUMNA` o `tarea` cuando pueden iniciar una producción válida.
- Generar tokens de recuperación para cadenas sin cerrar, evitando errores en cascada.
- Marcar errores estructurales importantes como `CRITICO`.

---

## Reportes generados

Cuando el análisis finaliza correctamente, la aplicación genera los siguientes archivos:

| Archivo | Descripción |
|---|---|
| `01_tablero_kanban.html` | Reporte visual tipo Kanban |
| `02_carga_responsable.html` | Reporte de tareas por responsable |
| `03_resumen_tablero.html` | Resumen general del tablero |
| `04_tokens_errores.html` | Tabla de tokens y errores |
| `arbol.dot` | Código Graphviz del árbol de derivación |
| `arbol.png` | Imagen del árbol de derivación generada con Graphviz |

Los archivos se guardan en la carpeta `reportes/`.

---

## Requisitos previos

Antes de compilar el proyecto, se recomienda tener instalado:

- Qt Creator.
- Qt 5.15 o Qt 6.x.
- Compilador compatible con C++17.
- CMake 3.16 o superior.
- Graphviz, para generar `arbol.png`.

Para verificar Graphviz:

```bash
dot -V
```

Si el comando no es reconocido, agrega Graphviz al `PATH` del sistema.

En Windows, una ruta común es:

```txt
C:\Program Files\Graphviz\bin
```

---

## Compilación con CMake

Desde una terminal en la raíz del proyecto:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

Luego ejecuta el binario generado.

---

## Ejecución desde Qt Creator

1. Abrir Qt Creator.
2. Seleccionar **Open Project**.
3. Abrir el archivo `CMakeLists.txt`.
4. Configurar el kit de compilación.
5. Compilar el proyecto.
6. Ejecutar la aplicación.
7. Cargar un archivo `.task`.
8. Presionar **Analizar**.

---

## Uso de la aplicación

1. Presionar **Cargar .task**.
2. Seleccionar un archivo válido o inválido.
3. Revisar el contenido en el editor.
4. Presionar **Analizar**.
5. Revisar la tabla de tokens.
6. Revisar la tabla de errores.
7. Abrir la carpeta de reportes.
8. Verificar los HTML generados y el árbol de derivación.

---

## Ejemplo válido

```task
TABLERO "Proyecto TaskScript Completo" {
    COLUMNA "Por Hacer" {
        tarea: "Diseñar tabla de transiciones del AFD" [prioridad: ALTA, responsable: "Yovana", fecha_limite: 2026-05-03],
        tarea: "Documentar expresión regular del lexer" [prioridad: MEDIA, responsable: "Carlos", fecha_limite: 2026-05-04],
    };

    COLUMNA "En Progreso" {
        tarea: "Implementar parser descendente recursivo" [prioridad: ALTA, responsable: "Yovana", fecha_limite: 2026-05-07],
    };

    COLUMNA "Completado" {
        tarea: "Crear estructura inicial del proyecto" [prioridad: BAJA, responsable: "Carlos", fecha_limite: 2026-04-28],
    };
};
```

---

## Ejemplos de errores detectados

### Cadena sin cerrar

```task
TABLERO "ErrorCadena {
   COLUMNA "Por Hacer" {
       tarea: "Tarea 1" [prioridad: ALTA, responsable: "Ana", fecha_limite: 2026-05-01],
   };
};
```

### Carácter no permitido dentro de cadena

```task
TABLERO "ErrorLexico" {
   COLUMNA "Por Hacer" {
       tarea: "Tarea@" [prioridad: ALTA, responsable: "Ana", fecha_limite: 2026-05-01],
   };
};
```

### Falta de llave de apertura

```task
TABLERO "ErrorEstructura"
   COLUMNA "Por Hacer" {
       tarea: "Tarea 1" [prioridad: ALTA, responsable: "Ana", fecha_limite: 2026-05-01],
   };
};
```

---

## Salidas esperadas

Al ejecutar un archivo correcto:

```txt
No se encontraron errores.
Se generaron los reportes HTML.
Se generó arbol.dot.
Se generó arbol.png si Graphviz está configurado.
```

Al ejecutar un archivo con errores:

```txt
Se muestra la tabla de errores.
Se genera el reporte 04_tokens_errores.html.
No se generan los reportes funcionales completos del tablero.
```

---

## Notas importantes

- El proyecto no utiliza `std::regex`.
- El parser fue implementado manualmente.
- No se utilizan generadores como ANTLR, Bison, Yacc o Flex.
- El archivo `.task` debe iniciar con `TABLERO`.
- Las columnas válidas son únicamente `"Por Hacer"`, `"En Progreso"` y `"Completado"`.
- Cada tarea debe incluir `prioridad`, `responsable` y `fecha_limite`.



# Proyecto 1 - MedLexer

<p align="center">
  <img src="MedLexer/docs/img/logo.png" alt="Logo USAC" width="140">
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
| Proyecto | Proyecto 1 |
| Nombre | MedLexer |
| Lenguaje | C++17 |
| Interfaz gráfica | Qt Widgets / Qt Creator |
| Tipo de aplicación | Aplicación de escritorio |
| Entrada | Archivos `.med` |
| Salidas | Reportes HTML, tabla de tokens, tabla de errores y archivo DOT |
| Herramienta adicional | Graphviz |

---

## Descripción general

**MedLexer** es una aplicación de escritorio desarrollada en **C++17 con Qt Widgets**, cuyo objetivo es cargar, analizar e interpretar archivos con extensión `.med` escritos bajo el mini-lenguaje **MedLang**.

El lenguaje MedLang permite representar información estructurada de un sistema hospitalario, incluyendo pacientes, médicos, citas y diagnósticos. El sistema procesa el archivo de entrada, identifica los tokens válidos, reporta errores léxicos y sintácticos, construye un modelo interno del hospital y genera reportes visuales en formato HTML.

La aplicación implementa dos fases principales del análisis de lenguajes:

1. **Análisis léxico**, mediante un Autómata Finito Determinista implementado manualmente.
2. **Análisis sintáctico**, mediante un parser básico que valida la estructura general del archivo `.med`.

Además, el sistema genera un archivo `hospital.dot`, el cual puede visualizarse con **Graphviz** para representar la jerarquía del hospital y sus relaciones principales.

---

## Objetivo del proyecto

Desarrollar una herramienta gráfica capaz de cargar, analizar y validar archivos `.med`, generando como resultado:

- Tabla de tokens reconocidos.
- Tabla de errores léxicos y sintácticos.
- Reporte de historial de pacientes.
- Reporte de carga de médicos por especialidad.
- Reporte de agenda de citas con detección de conflictos.
- Reporte estadístico general del hospital.
- Archivo `hospital.dot` con la estructura del hospital.
- Imagen `hospital.png`, si el archivo DOT se procesa con Graphviz.

---

## Tecnologías utilizadas

| Tecnología | Uso |
|---|---|
| C++17 | Lenguaje principal del proyecto |
| Qt Creator | Entorno de desarrollo recomendado |
| Qt Widgets | Construcción de la interfaz gráfica |
| CMake | Sistema de construcción del proyecto |
| STL | Manejo de vectores, cadenas, mapas, archivos y recorridos |
| HTML + CSS | Generación de reportes visuales |
| Graphviz | Visualización del archivo `hospital.dot` |

---

## Estructura del proyecto

```txt
LFP_1S2026_201703689/
├── Proyecto1/
│   ├── src/
│   │   ├── main.cpp
│   │   ├── MainWindow.h
│   │   ├── MainWindow.cpp
│   │   ├── Token.h
│   │   ├── Token.cpp
│   │   ├── ErrorManager.h
│   │   ├── ErrorManager.cpp
│   │   ├── LexicalAnalyzer.h
│   │   ├── LexicalAnalyzer.cpp
│   │   ├── ParserBasico.h
│   │   ├── ParserBasico.cpp
│   │   ├── HospitalData.h
│   │   ├── HospitalData.cpp
│   │   ├── Paciente.h
│   │   ├── Paciente.cpp
│   │   ├── Medico.h
│   │   ├── Medico.cpp
│   │   ├── Cita.h
│   │   ├── Cita.cpp
│   │   ├── Diagnostico.h
│   │   ├── Diagnostico.cpp
│   │   ├── ReporteGenerado.h
│   │   └── ReporteGenerado.cpp
│   ├── docs/
│   │   ├── img/
│   │   │   └── logo.png
│   │   ├── Manual_Tecnico.pdf
│   │   └── Manual_Usuario.pdf
│   ├── examples/
│   ├── tests/
│   └── CMakeLists.txt
├── README.md
└── .gitignore
```

---

## Componentes principales

| Clase | Responsabilidad |
|---|---|
| `Token` | Representa cada unidad léxica reconocida por el analizador |
| `ErrorManager` | Administra y almacena errores léxicos y sintácticos |
| `LexicalAnalyzer` | Implementa el AFD manual para generar tokens desde el archivo `.med` |
| `ParserBasico` | Interpreta la secuencia de tokens y construye el modelo interno del hospital |
| `HospitalData` | Almacena pacientes, médicos, citas, diagnósticos y nombre del hospital |
| `Paciente` | Representa los datos de un paciente registrado |
| `Medico` | Representa los datos de un médico y su especialidad |
| `Cita` | Representa la relación entre paciente, médico, fecha y hora |
| `Diagnostico` | Representa la condición médica, medicamento y dosis de un paciente |
| `ReportGenerator` | Genera reportes HTML y el archivo `hospital.dot` |
| `MainWindow` | Integra la interfaz gráfica y coordina el flujo de análisis |

---

## Flujo general del sistema

```txt
Archivo .med
   ↓
MainWindow / GUI
   ↓
LexicalAnalyzer
   ↓
Tokens + ErrorManager
   ↓
ParserBasico
   ↓
HospitalData
   ↓
ReportGenerator
   ↓
Reportes HTML + hospital.dot
```

---

## Lenguaje MedLang

El lenguaje **MedLang** permite definir un hospital con cuatro secciones principales:

- `PACIENTES`
- `MEDICOS`
- `CITAS`
- `DIAGNOSTICOS`

Cada sección contiene registros con atributos específicos. La estructura base del archivo es la siguiente:

```med
HOSPITAL {
    PACIENTES {
        paciente: "María García" [edad: 45, tipo_sangre: "A+", habitacion: 302],
    };

    MEDICOS {
        medico: "Dr. Roberto Juárez" [especialidad: CARDIOLOGIA, codigo: "MED-001"],
    };

    CITAS {
        cita: "María García" con "Dr. Roberto Juárez" [fecha: 2025-04-10, hora: 09:00],
    };

    DIAGNOSTICOS {
        diagnostico: "María García" [condicion: "Hipertensión Arterial", medicamento: "Losartán 50mg", dosis: DIARIA],
    };
};
```

También se permite definir un nombre para el hospital usando una cadena después de dos puntos:

```med
HOSPITAL: "Hospital General San Carlos" {
    PACIENTES {
        paciente: "Ana López" [edad: 34, tipo_sangre: "O+", habitacion: 101],
    };
};
```

---

## Tokens reconocidos

| Tipo | Ejemplos |
|---|---|
| Palabras reservadas principales | `HOSPITAL`, `PACIENTES`, `MEDICOS`, `CITAS`, `DIAGNOSTICOS` |
| Registros | `paciente`, `medico`, `cita`, `diagnostico` |
| Atributos | `edad`, `tipo_sangre`, `habitacion`, `especialidad`, `codigo`, `fecha`, `hora`, `condicion`, `medicamento`, `dosis` |
| Cadenas | `"María García"`, `"Hipertensión Arterial"` |
| Enteros | `45`, `302`, `410` |
| Fechas | `2025-04-10` |
| Horas | `09:00`, `14:30` |
| Códigos ID | `MED-001`, `PAC-001` |
| Enumeraciones de especialidad | `CARDIOLOGIA`, `NEUROLOGIA`, `PEDIATRIA`, `CIRUGIA`, `MEDICINA_GENERAL`, `ONCOLOGIA` |
| Enumeraciones de dosis | `DIARIA`, `CADA_8_HORAS`, `CADA_12_HORAS`, `SEMANAL` |
| Tipos de sangre | `A+`, `A-`, `B+`, `B-`, `O+`, `O-`, `AB+`, `AB-` |
| Delimitadores | `{`, `}`, `[`, `]`, `:`, `,`, `;` |

---

## Gramática Libre de Contexto

La estructura principal del lenguaje puede representarse mediante la siguiente gramática simplificada:

```bnf
<programa> ::= HOSPITAL <nombre_hospital> "{" <secciones> "}" ";"

<nombre_hospital> ::= ":" CADENA
                    | ε

<secciones> ::= <seccion> <secciones>
              | <seccion>

<seccion> ::= <seccion_pacientes>
            | <seccion_medicos>
            | <seccion_citas>
            | <seccion_diagnosticos>

<seccion_pacientes> ::= PACIENTES "{" <lista_pacientes> "}" ";"
<lista_pacientes> ::= <paciente> "," <lista_pacientes>
                    | <paciente> ","
                    | <paciente>

<paciente> ::= paciente ":" CADENA "[" <atributos_paciente> "]"
<atributos_paciente> ::= edad ":" ENTERO "," tipo_sangre ":" CADENA "," habitacion ":" ENTERO

<seccion_medicos> ::= MEDICOS "{" <lista_medicos> "}" ";"
<lista_medicos> ::= <medico> "," <lista_medicos>
                  | <medico> ","
                  | <medico>

<medico> ::= medico ":" CADENA "[" <atributos_medico> "]"
<atributos_medico> ::= especialidad ":" ESPECIALIDAD "," codigo ":" ID

<seccion_citas> ::= CITAS "{" <lista_citas> "}" ";"
<lista_citas> ::= <cita> "," <lista_citas>
                | <cita> ","
                | <cita>

<cita> ::= cita ":" CADENA con CADENA "[" <atributos_cita> "]"
<atributos_cita> ::= fecha ":" FECHA "," hora ":" HORA

<seccion_diagnosticos> ::= DIAGNOSTICOS "{" <lista_diagnosticos> "}" ";"
<lista_diagnosticos> ::= <diagnostico> "," <lista_diagnosticos>
                       | <diagnostico> ","
                       | <diagnostico>

<diagnostico> ::= diagnostico ":" CADENA "[" <atributos_diagnostico> "]"
<atributos_diagnostico> ::= condicion ":" CADENA "," medicamento ":" CADENA "," dosis ":" DOSIS
```

---

## Análisis léxico

El análisis léxico está implementado en la clase `LexicalAnalyzer`.

Este componente recorre el contenido del archivo carácter por carácter mediante un **Autómata Finito Determinista manual**. El lexer clasifica la entrada en letras, dígitos, guiones, dos puntos, símbolos, comillas, espacios en blanco y caracteres no permitidos.

La expresión regular documentada para el analizador es:

```txt
L = [a-zA-Z0-9_\-,+]
N = [0-9]
S = [();,\[\]{}:]
W = [\t\n\r]
F = NNNN-NN-NN
H = NN:NN

Expresión regular simplificada:
(L*|N*|"(L|W)*"|S|W|F|H)*#

Expresión regular extendida:
(L*|N*|"(L|W)*"|S|W|NNNN-NN-NN|NN:NN)*#
```

El proyecto no utiliza `std::regex` para la tokenización principal. El reconocimiento se realiza con estados explícitos dentro del lexer.

---

## Análisis sintáctico

El parser está implementado en la clase `ParserBasico`.

Este componente recibe el vector de tokens generado por el lexer y valida la estructura del archivo `.med`. A partir de los tokens reconocidos, construye un objeto `HospitalData` con la información procesada.

| Producción / Sección | Método principal |
|---|---|
| Hospital | `parseHospital()` |
| Pacientes | `parseSeccionPacientes()` |
| Médicos | `parseSeccionMedicos()` |
| Citas | `parseSeccionCitas()` |
| Diagnósticos | `parseSeccionDiagnosticos()` |
| Registro de paciente | `parsePaciente()` |
| Registro de médico | `parseMedico()` |
| Registro de cita | `parseCita()` |
| Registro de diagnóstico | `parseDiagnostico()` |

---

## Recuperación de errores

El sistema no se detiene al encontrar el primer error. En su lugar, acumula los errores detectados mediante la clase `ErrorManager` y continúa el análisis cuando es posible.

La recuperación contempla:

- Registro de errores léxicos con línea y columna.
- Registro de errores sintácticos durante el parseo.
- Manejo de cadenas sin cerrar como errores críticos.
- Validación de fechas con formato `AAAA-MM-DD`.
- Validación de horas con formato `HH:MM`.
- Validación de edades positivas y no mayores a 100 años.
- Validación de especialidades, dosis y tipos de sangre permitidos.
- Sincronización en delimitadores como `]`, `}`, `;` y `,` para reducir errores en cascada.

---

## Reportes generados

Cuando el análisis finaliza, la aplicación genera los siguientes archivos:

| Archivo | Descripción |
|---|---|
| `reporte_tokens.html` | Tabla completa de tokens reconocidos |
| `reporte_errores.html` | Tabla de errores léxicos y sintácticos encontrados |
| `reporte_pacientes.html` | Historial de pacientes, diagnóstico activo y medicamento asociado |
| `reporte_medicos.html` | Carga de médicos por especialidad, citas y pacientes atendidos |
| `reporte_agenda.html` | Agenda de citas ordenada con detección de conflictos de horario |
| `reporte_estadistico.html` | Estadísticas generales del hospital |
| `hospital.dot` | Diagrama Graphviz de la estructura del hospital |

Los archivos se generan en la ruta de ejecución del programa.

---

## Interfaz gráfica

La interfaz gráfica permite:

- Cargar archivos `.med`.
- Visualizar el contenido del archivo en un editor de texto.
- Ejecutar el análisis léxico y sintáctico.
- Consultar la tabla de tokens reconocidos.
- Consultar la tabla de errores detectados.
- Visualizar un resumen de la información del hospital.
- Abrir los reportes HTML generados.
- Abrir el archivo `hospital.dot`.

---

## Requisitos previos

Antes de compilar el proyecto, se recomienda tener instalado:

- Qt Creator.
- Qt 5.15 o Qt 6.x.
- Compilador compatible con C++17.
- CMake 3.16 o superior.
- Graphviz, para generar una imagen a partir de `hospital.dot`.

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

Desde una terminal en la carpeta `Proyecto1`:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

Luego ejecuta el binario generado.

---

## Ejecución desde Qt Creator

1. Abrir **Qt Creator**.
2. Seleccionar **Open Project**.
3. Abrir el archivo `CMakeLists.txt` ubicado dentro de `Proyecto1`.
4. Configurar el kit de compilación compatible con Qt 5.15 o Qt 6.x.
5. Presionar **Configure Project**.
6. Compilar el proyecto.
7. Ejecutar la aplicación.
8. Cargar un archivo `.med`.
9. Presionar el botón de análisis.

---

## Uso de la aplicación

1. Presionar **Cargar archivo**.
2. Seleccionar un archivo con extensión `.med`.
3. Revisar el contenido cargado en el editor.
4. Presionar **Analizar**.
5. Revisar la tabla de tokens.
6. Revisar la tabla de errores.
7. Consultar el resumen del hospital.
8. Abrir los reportes HTML generados.
9. Visualizar `hospital.dot` o convertirlo a imagen con Graphviz.

---

## Generar imagen con Graphviz

Después de ejecutar el análisis, se genera el archivo `hospital.dot`. Para convertirlo en imagen PNG, abrir una terminal en la carpeta donde fue generado y ejecutar:

```bash
dot -Tpng hospital.dot -o hospital.png
```

---

## Ejemplo válido

```med
HOSPITAL: "Hospital General San Carlos" {
    PACIENTES {
        paciente: "María García" [edad: 45, tipo_sangre: "A+", habitacion: 302],
        paciente: "Carlos Mendoza" [edad: 62, tipo_sangre: "O-", habitacion: 410],
    };

    MEDICOS {
        medico: "Dr. Roberto Juárez" [especialidad: CARDIOLOGIA, codigo: "MED-001"],
        medico: "Dra. Ana Solís" [especialidad: NEUROLOGIA, codigo: "MED-002"],
    };

    CITAS {
        cita: "María García" con "Dr. Roberto Juárez" [fecha: 2025-04-10, hora: 09:00],
        cita: "Carlos Mendoza" con "Dra. Ana Solís" [fecha: 2025-04-10, hora: 11:30],
    };

    DIAGNOSTICOS {
        diagnostico: "María García" [condicion: "Hipertensión Arterial", medicamento: "Losartán 50mg", dosis: DIARIA],
    };
};
```

---

## Ejemplos de errores detectados

### Tipo de sangre inválido

```med
HOSPITAL {
    PACIENTES {
        paciente: "Luis Pérez" [edad: 30, tipo_sangre: "O++", habitacion: 201],
    };
};
```

### Fecha inválida

```med
HOSPITAL {
    CITAS {
        cita: "Luis Pérez" con "Dr. Ruiz" [fecha: 2025-13-01, hora: 09:00],
    };
};
```

### Hora fuera de rango

```med
HOSPITAL {
    CITAS {
        cita: "Luis Pérez" con "Dr. Ruiz" [fecha: 2025-04-10, hora: 25:00],
    };
};
```

### Cadena sin cerrar

```med
HOSPITAL {
    PACIENTES {
        paciente: "Luis Pérez [edad: 30, tipo_sangre: "O+", habitacion: 201],
    };
};
```

---

## Salidas esperadas

Al ejecutar un archivo correcto:

```txt
El análisis terminó correctamente.
Se actualizaron tokens, errores, resumen y reportes.
Se generaron los reportes HTML.
Se generó hospital.dot.
```

Al ejecutar un archivo con errores:

```txt
Se muestra la tabla de errores.
Se genera el reporte de errores.
El sistema conserva los tokens reconocidos y continúa el análisis cuando es posible.
```

---

## Notas importantes

- El proyecto no utiliza `std::regex` para la tokenización principal.
- El AFD está implementado manualmente en `LexicalAnalyzer`.
- El parser está implementado manualmente en `ParserBasico`.
- No se utilizan generadores como ANTLR, Bison, Yacc, Flex o JFlex.
- El archivo `.med` debe iniciar con la palabra reservada `HOSPITAL`.
- Las secciones principales reconocidas son `PACIENTES`, `MEDICOS`, `CITAS` y `DIAGNOSTICOS`.
- Las fechas deben seguir el formato `AAAA-MM-DD`.
- Las horas deben seguir el formato `HH:MM` en formato de 24 horas.
- Los reportes HTML y `hospital.dot` se generan en la ruta desde donde se ejecuta el programa.

---

## Solución de problemas

Si Qt Creator muestra errores extraños de configuración o compilación:

1. Cerrar Qt Creator.
2. Eliminar la carpeta `build` generada por CMake.
3. Eliminar la carpeta `.qtcreator`, si existe.
4. Abrir nuevamente `CMakeLists.txt` desde Qt Creator.
5. Configurar otra vez el kit de compilación.
6. Compilar y ejecutar el proyecto.

Si Graphviz no genera la imagen:

1. Verificar que Graphviz esté instalado.
2. Ejecutar `dot -V` en la terminal.
3. Agregar Graphviz al `PATH` si el comando no es reconocido.
4. Ejecutar nuevamente:

```bash
dot -Tpng hospital.dot -o hospital.png
```

# Gramática Libre de Contexto - TaskScript

```bnf
<programa> ::= TABLERO CADENA "{" <columnas> "}" ";"

<columnas> ::= <columna> <columnas>
             | <columna>

<columna> ::= COLUMNA CADENA "{" <tareas> "}" ";"

<tareas> ::= <tarea> "," <tareas>
           | <tarea>
           | <tarea> ","

<tarea> ::= tarea ":" CADENA "[" <atributos> "]"

<atributos> ::= <atributo> "," <atributos>
              | <atributo>

<atributo> ::= prioridad ":" <prioridad>
             | responsable ":" CADENA
             | fecha_limite ":" FECHA

<prioridad> ::= ALTA | MEDIA | BAJA
```

Se permite coma final después de la última tarea para aceptar los ejemplos del enunciado.

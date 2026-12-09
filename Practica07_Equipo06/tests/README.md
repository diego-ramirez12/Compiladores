# Pruebas

Este directorio contiene los casos utilizados para verificar la generación de código intermedio de MiniC de la Práctica 7, así como las pruebas del análisis semántico, las pruebas unitarias y las pruebas conservadas de las prácticas anteriores.

Las pruebas se encuentran organizadas de la siguiente forma:

```text
tests/
├── README.md
├── lexer_driver.c
├── symbol_unit.c
├── scope_unit.c
├── symbol_table_unit.c
├── semantic_unit.c
├── p07_public/
│   ├── README.md
│   ├── casos.json
│   ├── casos/
│   ├── esperados/
│   ├── ejecutar_pruebas.sh
│   ├── ejecutar_pruebas.py
│   └── validar_ir.py
├── ir_custom/
│   ├── README.md
│   └── run_custom_tests.sh
├── p06_public/
│   ├── README.md
│   ├── cases.txt
│   ├── casos/
│   ├── esperados/
│   └── ejecutar_pruebas.sh
├── public/
│   ├── README.md
│   ├── cases.txt
│   ├── inputs/
│   ├── expected/
│   └── run_public_tests.sh
├── semantic_custom/
│   └── run_custom_tests.sh
├── lexer_public/
│   ├── README.md
│   ├── inputs/
│   ├── expected/
│   └── run_public_tests.sh
├── lexer_custom/
│   ├── inputs/
│   └── expected/
├── parser_custom/
│   ├── inputs/
│   └── run_custom_tests.sh
├── ast_custom/
│   ├── inputs/
│   ├── expected/
│   └── run_ast_tests.sh
├── public_p4/
│   ├── README.md
│   ├── inputs/
│   ├── expected/
│   └── run_public_tests.sh
└── public_p3/
    ├── README.md
    ├── inputs/
    ├── expected/
    └── run_public_tests.sh
```

## Ejecución

Los comandos deben ejecutarse desde la raíz del proyecto.

Para ejecutar todos los conjuntos de pruebas se requiere GCC, Make, Bash y Python 3.

### Pruebas públicas de la Práctica 7

```text
make test-p07-public
```

Ejecuta las 30 pruebas públicas correspondientes a la Práctica 7.

Estas pruebas verifican la generación de código intermedio para expresiones, declaraciones, asignaciones, sentencias `print`, condicionales, ciclos y operadores lógicos.

### Pruebas propias de generación de código intermedio

```text
make test-ir-custom
```

Ejecuta cinco casos adicionales para comprobar el sombreado, el cortocircuito, las declaraciones dentro de estructuras de control y la ausencia de IR ante errores semánticos.

### Pruebas públicas de la Práctica 6

```text
make test-p06-public
```

Ejecuta las 24 pruebas públicas correspondientes a la Práctica 6, adaptadas al contrato de salida actual del compilador.

Estas pruebas verifican la compatibilidad de tipos, las reglas de los operadores, las condiciones booleanas y la detección de errores semánticos.

### Pruebas públicas de la Práctica 5

```text
make test
```

Ejecuta las 24 pruebas públicas correspondientes a la Práctica 5, adaptadas a las reglas semánticas y al contrato de salida actual.

Estas pruebas verifican las reglas semánticas relacionadas con declaraciones, ámbitos, visibilidad, redeclaraciones y shadowing, además de conservar el manejo de errores léxicos y sintácticos.

### Pruebas propias del análisis semántico

```text
make test-semantic-custom
```

Ejecuta siete casos adicionales para comprobar el comportamiento del analizador semántico.

### Pruebas unitarias

```text
make test-unit
```

Ejecuta las pruebas individuales de los módulos `Symbol`, `Scope`, `SymbolTable` y `SemanticAnalyzer`.

### Pruebas de regresión del lexer

```text
make test-lexer
```

Compila `tests/lexer_driver.c` junto con el lexer actual y ejecuta las 23 pruebas públicas heredadas de las Prácticas 1 y 2.

### Ejecución conjunta

```text
make test-all
```

Ejecuta:

1. las pruebas públicas de la Práctica 5;
2. las pruebas públicas de regresión del lexer;
3. las pruebas unitarias de los módulos semánticos;
4. las pruebas propias del análisis semántico;
5. las pruebas públicas de la Práctica 6;
6. las pruebas públicas de la Práctica 7;
7. las pruebas propias de generación de código intermedio.

Actualmente la ejecución conjunta verifica un total de 117 casos:

```text
Pruebas públicas P05:        24/24
Pruebas públicas P06:        24/24
Pruebas públicas P07:        30/30
Pruebas lexer:               23/23
Pruebas unitarias:             4/4
Pruebas propias semánticas:    7/7
Pruebas propias de IR:         5/5
----------------------------------
Total:                     117/117
```

## Pruebas públicas de la Práctica 7

El directorio `p07_public/` contiene las 30 pruebas proporcionadas para la Práctica 7.

Estas pruebas verifican casos relacionados con:

- programas vacíos, comentarios y bloques vacíos;
- literales enteros y booleanos;
- identificadores;
- operadores aritméticos;
- negativo unario;
- operadores relacionales y de igualdad;
- precedencia y asociatividad;
- declaraciones con y sin inicializador;
- asignaciones;
- sentencias `print`;
- variables internas y shadowing;
- condicionales y ciclos;
- estructuras de control anidadas;
- cortocircuito de los operadores lógicos;
- declaraciones dentro de ramas y ciclos;
- errores léxicos, sintácticos y semánticos;
- determinismo de la representación intermedia.

Para los programas válidos se comprueba:

- código de salida `0`;
- `stderr` vacío;
- formato válido de la representación intermedia;
- metadatos de las variables internas;
- referencias básicas de variables, temporales y etiquetas;
- determinismo de la salida.

La salida válida contiene las secciones:

```text
.variables
.code
```

En `.variables` se registran las variables internas y sus tipos, mientras que en `.code` se encuentran las instrucciones y etiquetas generadas.

Para los programas inválidos se comprueba:

- código de salida distinto de cero;
- `stdout` vacío;
- presencia de diagnósticos en `stderr`.

El ejecutor utiliza el validador:

```text
tests/p07_public/validar_ir.py
```

Este archivo también se utiliza en las pruebas de regresión de las prácticas anteriores para comprobar el formato de la IR.

Las propiedades esperadas de las traducciones y los diagnósticos deben revisarse adicionalmente mediante:

```text
tests/p07_public/esperados/CASOS.md
```

La descripción de las pruebas y sus instrucciones se encuentran en:

```text
tests/p07_public/README.md
```

Los controles automáticos no garantizan por sí solos la correctitud de la traducción. También deben revisarse los tipos, el orden de evaluación, el sombreado, el cortocircuito y el flujo de control de las instrucciones generadas.

Las 30 pruebas finalizaron correctamente.

## Pruebas propias de generación de código intermedio

El directorio `ir_custom/` contiene cinco pruebas adicionales desarrolladas para verificar el comportamiento del generador de código intermedio.

| Prueba | Resultado esperado | Propósito principal |
|---|---|---|
| `shadowing_orden` | Válido | Verificar el shadowing y el orden de visibilidad de las variables. |
| `variables_en_ramas` | Válido | Verificar que las declaraciones de diferentes ramas tengan identificadores internos independientes. |
| `cortocircuito_anidado` | Válido | Comprobar los saltos y el orden de las instrucciones en expresiones lógicas anidadas. |
| `declaracion_en_ciclo` | Válido | Verificar que los inicializadores permanezcan dentro del ciclo y que las declaraciones sin inicializador no generen asignaciones. |
| `error_sin_ir_parcial` | Inválido | Verificar que un error semántico impida la impresión de código intermedio. |

El script:

```text
tests/ir_custom/run_custom_tests.sh
```

genera los archivos de entrada y las traducciones esperadas en archivos temporales.

Para los programas válidos se comprueba:

- código de salida `0`;
- `stderr` vacío;
- coincidencia exacta de la IR generada con la traducción esperada de nuestra implementación.

Para el programa inválido se comprueba:

- código de salida distinto de cero;
- `stdout` vacío;
- presencia del diagnóstico correspondiente al identificador no declarado.

Los archivos temporales se eliminan al finalizar la ejecución.

Las cinco pruebas finalizaron correctamente.

## Pruebas públicas de la Práctica 6

El directorio `p06_public/` contiene las 24 pruebas proporcionadas para la Práctica 6.

Estas pruebas verifican casos relacionados con:

- declaraciones e inicializadores;
- compatibilidad de tipos en asignaciones;
- operadores aritméticos;
- negativo unario;
- operadores relacionales;
- operadores de igualdad;
- operadores lógicos;
- condiciones booleanas en `if` y `while`;
- resolución de identificadores;
- shadowing;
- múltiples errores semánticos;
- prevención de errores en cascada.

El ejecutor fue adaptado al contrato de salida de la Práctica 7, debido a que los programas válidos generan código intermedio en lugar del mensaje de éxito utilizado en P06.

Para los programas válidos se comprueba:

- código de salida `0`;
- `stderr` vacío;
- representación intermedia estructuralmente válida en `stdout`.

Para los programas inválidos se comprueba:

- código de salida distinto de cero;
- `stdout` vacío;
- presencia de diagnósticos en `stderr`.

Los diagnósticos, tipos y posiciones esperados deben revisarse adicionalmente mediante:

```text
tests/p06_public/esperados/CASOS.md
```

La descripción de las pruebas y sus instrucciones se encuentran en:

```text
tests/p06_public/README.md
```

Las 24 pruebas finalizaron correctamente.

## Pruebas públicas de la Práctica 5

El directorio `public/` contiene las 24 pruebas proporcionadas para la Práctica 5, adaptadas a las reglas semánticas y al contrato de salida del compilador actual.

Estas pruebas verifican casos relacionados con:

- programas vacíos;
- declaraciones globales;
- uso válido de identificadores;
- uso de variables no declaradas;
- uso antes de declaración;
- redeclaraciones globales y locales;
- visibilidad en bloques anidados;
- uso de variables fuera de su ámbito;
- shadowing;
- bloques hermanos;
- inicializadores;
- múltiples errores semánticos;
- identificadores utilizados en expresiones y condiciones;
- sentencias `if` y `while`;
- compatibilidad con las reglas de tipos incorporadas en P06;
- errores sintácticos y léxicos.

Para los programas válidos se comprueba:

- código de salida `0`;
- `stderr` vacío;
- representación intermedia estructuralmente válida en `stdout`.

Para comprobar el formato de la IR se utiliza:

```text
tests/p07_public/validar_ir.py
```

Para los programas inválidos se comprueba:

- código de salida distinto de cero;
- `stdout` vacío;
- presencia de diagnósticos en `stderr`.

El caso `p20_types_deferred` fue adaptado a las reglas semánticas incorporadas en la Práctica 6.

Aunque originalmente este programa era aceptado en P05, actualmente debe rechazarse debido a las incompatibilidades de tipos que contiene.

Los nombres, posiciones y causas de los diagnósticos deben revisarse adicionalmente mediante:

```text
tests/public/expected/CASOS.md
```

La descripción de las pruebas y sus instrucciones se encuentran en:

```text
tests/public/README.md
```

Las 24 pruebas finalizaron correctamente.

## Pruebas propias del análisis semántico

El directorio `semantic_custom/` contiene siete pruebas adicionales desarrolladas para verificar el comportamiento del analizador semántico.

| Prueba | Resultado esperado | Propósito principal |
|---|---|---|
| `shadowing_multinivel` | Válido | Verificar shadowing en tres niveles de ámbito. |
| `errores_acumulados` | Inválido | Detectar múltiples errores semánticos dentro de un programa. |
| `uso_fuera_de_ambito` | Inválido | Detectar una variable utilizada después de abandonar su ámbito. |
| `bloques_hermanos` | Válido | Verificar declaraciones independientes en bloques hermanos. |
| `tipos_incompatibles` | Inválido | Verificar la detección de incompatibilidades de tipos. |
| `operandos_no_declarados` | Inválido | Detectar identificadores no declarados dentro de expresiones. |
| `trescientas_variables` | Válido | Verificar el crecimiento dinámico de la tabla de símbolos. |

El script:

```text
tests/semantic_custom/run_custom_tests.sh
```

genera los archivos de entrada temporales y comprueba:

- el código de salida correspondiente;
- la validez estructural de la IR en los programas aceptados;
- la ausencia de IR en los programas inválidos;
- la presencia o ausencia de diagnósticos;
- la cantidad de errores esperados;
- los nombres y posiciones de los identificadores involucrados en los casos inválidos.

Las pruebas fueron adaptadas al contrato de salida de la Práctica 7, conservando las validaciones semánticas de las prácticas anteriores.

Las siete pruebas finalizaron correctamente.

## Pruebas unitarias

Se agregaron cuatro pruebas para verificar individualmente los módulos incorporados en la Práctica 5.

| Archivo | Propósito principal |
|---|---|
| `symbol_unit.c` | Verificar la creación, almacenamiento y destrucción de símbolos. |
| `scope_unit.c` | Verificar la creación de ámbitos, sus niveles y la liberación de recursos. |
| `symbol_table_unit.c` | Verificar inserción, búsquedas, redeclaraciones, shadowing y ámbitos anidados. |
| `semantic_unit.c` | Verificar el recorrido del AST y la detección de errores semánticos. |

Estas pruebas utilizan `assert` para comprobar los resultados esperados.

Se ejecutan mediante:

```text
make test-unit
```

Las cuatro pruebas finalizaron correctamente.

## Pruebas propias del AST

El directorio `ast_custom/` conserva las seis pruebas propias desarrolladas durante la Práctica 4.

Estas pruebas verifican:

- asociatividad izquierda;
- precedencia completa;
- operadores unarios encadenados;
- bloques vacíos;
- condicionales anidados;
- ciclos anidados.

Los archivos se conservan como referencia de la implementación del AST.

No forman parte de `make test-all`, ya que sus salidas esperadas corresponden al formato de impresión de la Práctica 4.

## Pruebas propias del parser

El directorio `parser_custom/` conserva los 12 casos adicionales desarrollados durante la Práctica 3.

Estas pruebas cubren:

- bloques vacíos;
- estructuras de control anidadas;
- sentencias `if` y `while` sin bloque;
- recuperación después de múltiples errores;
- `else` sin un `if` asociado;
- llaves faltantes;
- operadores unarios;
- precedencia de expresiones;
- expresiones incompletas;
- errores léxicos y sintácticos.

Las pruebas se conservan como referencia del comportamiento sintáctico desarrollado anteriormente.

No forman parte de `make test-all`, debido a que algunos programas aceptados sintácticamente pueden ser rechazados por las reglas semánticas incorporadas en las Prácticas 5 y 6.

Además, la salida actual del compilador corresponde a la representación intermedia de la Práctica 7.

## Pruebas de regresión del lexer

El directorio `lexer_public/` conserva las pruebas públicas utilizadas durante las Prácticas 1 y 2.

Se mantienen:

- 10 pruebas públicas heredadas de la Práctica 1;
- 13 pruebas públicas incorporadas en la Práctica 2;
- 23 pruebas públicas de regresión en total.

Para ejecutar estas pruebas con la interfaz incremental actual del lexer se utiliza:

```text
tests/lexer_driver.c
```

Este programa solicita los tokens mediante la interfaz actual del lexer y los imprime con el formato utilizado en las prácticas anteriores.

De esta forma se comprueba que la incorporación del parser, el AST, el analizador semántico y el generador de código intermedio no haya modificado el comportamiento léxico previamente desarrollado.

La descripción detallada se encuentra en:

```text
tests/lexer_public/README.md
```

## Pruebas propias del lexer

El directorio `lexer_custom/` conserva las 10 pruebas propias desarrolladas durante las Prácticas 1 y 2.

Estas pruebas cubren casos como:

- múltiples caracteres inválidos;
- enteros largos;
- saltos de línea mediante `\r` y `\r\n`;
- casos límite de identificadores;
- secuencias de operadores;
- contenido de comentarios;
- separación entre números e identificadores;
- recuperación después de errores léxicos.

Los archivos se conservan como referencia de las pruebas del lexer.

El `Makefile` actual no incluye una regla específica para ejecutar automáticamente este conjunto.

## Pruebas públicas de la Práctica 4

El directorio:

```text
tests/public_p4/
```

conserva las 12 pruebas públicas utilizadas durante la Práctica 4.

Estas pruebas verificaban la construcción e impresión del AST utilizando el formato canónico.

En P04, un programa válido producía una salida como:

```text
AST:
Program
  VariableDeclaration(int, x)
Programa sintacticamente correcto.
```

En P07, la salida normal corresponde a la representación intermedia, organizada en las secciones `.variables` y `.code`.

Por esta razón, las salidas esperadas de las pruebas públicas de P04 ya no coinciden con el contrato de salida actual.

El directorio se conserva únicamente como referencia y respaldo de la práctica anterior.

## Pruebas públicas de la Práctica 3

El directorio:

```text
tests/public_p3/
```

conserva las 17 pruebas públicas utilizadas durante la Práctica 3.

Estas pruebas verificaban el reconocimiento sintáctico de los programas MiniC.

En P03, un programa válido producía únicamente:

```text
Programa sintacticamente correcto.
```

En P07, el compilador también verifica las reglas semánticas y de tipos, y genera la representación intermedia de los programas válidos.

Por esta razón, las pruebas públicas originales de P03 no forman parte de `make test` ni de `make test-all`.

El directorio se mantiene como referencia y respaldo de la práctica anterior.

## Compatibilidad con prácticas anteriores

La Práctica 7 conserva las funcionalidades del lexer, parser, AST y analizador semántico desarrolladas previamente.

Sin embargo, no todas las pruebas antiguas pueden ejecutarse sin modificaciones debido a los cambios en las validaciones semánticas y en el formato de salida.

La situación es la siguiente:

```text
Pruebas públicas P07       -> Sí, son las pruebas principales actuales.
Pruebas propias de IR      -> Sí.
Pruebas públicas P06       -> Sí, adaptadas a la salida de P07.
Pruebas públicas P05       -> Sí, adaptadas a las reglas y salida actuales.
Pruebas propias semánticas -> Sí.
Pruebas unitarias P05      -> Sí.
Pruebas públicas lexer     -> Sí, se utilizan como regresión.
Pruebas propias lexer      -> Se conservan como referencia.
Pruebas propias parser P3  -> Se conservan como referencia.
Pruebas propias AST P4     -> Se conservan como referencia.
Pruebas públicas P3        -> Se conservan como referencia.
Pruebas públicas P4        -> Se conservan como referencia.
```

Para verificar la implementación actual debe utilizarse:

```text
make test-all
```

## Pruebas de memoria

Además de las pruebas funcionales, la implementación fue verificada mediante Valgrind.

Se probaron:

- un programa válido con estructuras de control anidadas;
- un programa válido con operadores lógicos anidados;
- un programa con múltiples errores semánticos independientes.

Para verificar las estructuras de control anidadas se utilizó:

```text
valgrind --leak-check=full \
         --show-leak-kinds=all \
         ./minic tests/p07_public/casos/16_control_anidado.mc
```

Para verificar los operadores lógicos anidados se utilizó:

```text
valgrind --leak-check=full \
         --show-leak-kinds=all \
         ./minic tests/p07_public/casos/21_logicos_anidados.mc
```

También se verificó un programa con errores semánticos mediante:

```text
valgrind --leak-check=full \
         --show-leak-kinds=all \
         ./minic tests/p07_public/casos/30_error_independientes.mc
```

Los resultados obtenidos fueron:

| Caso | Reservas | Liberaciones | Errores de memoria |
|---|---:|---:|---:|
| Control anidado | 171 | 171 | 0 |
| Operadores lógicos anidados | 149 | 149 | 0 |
| Errores semánticos independientes | 36 | 36 | 0 |

En los tres casos se obtuvo:

```text
in use at exit: 0 bytes in 0 blocks
All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 0 errors from 0 contexts
```

Las ejecuciones realizadas confirmaron la liberación de los recursos de la IR, el AST y las tablas de símbolos en los casos probados.

También se conservan como referencia las pruebas de memoria realizadas durante las prácticas anteriores, relacionadas con la tabla de símbolos, el shadowing y la detección de múltiples errores semánticos.

```text
valgrind --leak-check=full \
         --show-leak-kinds=all \
         ./minic tests/public/inputs/p11_shadowing.mc
```

```text
valgrind --leak-check=full \
         --show-leak-kinds=all \
         ./minic tests/public/inputs/p16_multiple_errors.mc
```

En las verificaciones realizadas durante las prácticas anteriores no se detectaron fugas ni errores de memoria en estos casos.

## Resultado esperado

Las pruebas públicas de la Práctica 7 deben verificar que los programas válidos generen una representación intermedia con el formato establecido y que los inválidos produzcan los diagnósticos correspondientes sin imprimir IR.

Las pruebas propias de generación de código intermedio deben comprobar el sombreado, el cortocircuito, las declaraciones dentro de estructuras de control y la ausencia de IR parcial ante errores semánticos.

Las pruebas públicas de las Prácticas 5 y 6 deben verificar que se conserven las reglas semánticas y la compatibilidad de tipos.

Las pruebas propias del análisis semántico deben comprobar el comportamiento de los ámbitos, las declaraciones, la visibilidad y la recuperación ante errores.

Las pruebas unitarias deben verificar las operaciones de los módulos semánticos.

Las pruebas públicas de regresión del lexer deben producir exactamente la secuencia de tokens esperada para las funcionalidades implementadas en las Prácticas 1 y 2.

La ejecución conjunta puede realizarse mediante:

```text
make test-all
```

y debe finalizar sin pruebas fallidas.

El resultado actual es:

```text
Pruebas públicas P05:        24/24
Pruebas públicas P06:        24/24
Pruebas públicas P07:        30/30
Pruebas lexer:               23/23
Pruebas unitarias:             4/4
Pruebas propias semánticas:    7/7
Pruebas propias de IR:         5/5
----------------------------------
Total:                     117/117
```

Los resultados de las pruebas automáticas deben complementarse con la revisión de las propiedades esperadas de la representación intermedia, especialmente el orden de evaluación, los tipos, el sombreado, el cortocircuito y el flujo de control.
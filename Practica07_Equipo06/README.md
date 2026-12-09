# Práctica 7 — Generación de código intermedio de MiniC

Este proyecto corresponde a la Práctica 7 del curso de Compiladores y extiende el compilador desarrollado hasta la Práctica 6 para incorporar la generación de código intermedio de MiniC.

Se conservan el lexer, el parser descendente recursivo, el Árbol de Sintaxis Abstracta (AST), la tabla de símbolos con ámbitos anidados y la verificación de tipos. En esta práctica se incorpora un generador de código intermedio que traduce el AST de los programas válidos a una secuencia de instrucciones simples.

## Información general

| Campo | Información |
|---|---|
| Asignatura | Compiladores |
| Número de práctica | 7 |
| Semestre | 2027-1 |
| Equipo | 06 |

## Integrantes

| Nombre completo | Número de cuenta | Correo electrónico |
|---|---|---|
| Guzman Ramirez Diego Arturo | 321182324 | diego_aa@ciencias.unam.mx |
| Marcial Ahedo Andrick Iorel | 321304074 | marcialandrick@ciencias.unam.mx |

## Punto de partida

La Práctica 7 extiende el proyecto desarrollado en la Práctica 6.

Se conservaron:

- el lexer completo y su interfaz incremental;
- el parser descendente recursivo;
- los diagnósticos léxicos y sintácticos;
- la estrategia de recuperación ante errores;
- la construcción y liberación del AST;
- la precedencia y asociatividad de las expresiones;
- la tabla de símbolos;
- la administración de ámbitos anidados;
- la detección de variables no declaradas;
- la detección de redeclaraciones;
- las reglas de visibilidad y shadowing;
- la verificación de tipos;
- la detección de errores semánticos independientes;
- la información de línea y columna.

Sobre esta implementación se integró la infraestructura de código intermedio proporcionada en el material de la práctica y se desarrolló un generador encargado de traducir el AST.

Ahora el compilador genera una representación intermedia (IR) utilizando variables internas, temporales, etiquetas y saltos, respetando las reglas semánticas de MiniC.

## Contenido

La estructura principal del proyecto es:

```text
Practica07_Equipo06/
├── README.md
├── reporte.pdf
├── CHANGELOG.md
├── Makefile
├── include/
│   ├── lexer/
│   │   ├── lexer.h
│   │   └── token.h
│   ├── parser/
│   │   └── parser.h
│   ├── ast/
│   │   └── ast.h
│   ├── semantic/
│   │   ├── symbol.h
│   │   ├── scope.h
│   │   ├── symbol_table.h
│   │   └── semantic.h
│   └── ir/
│       ├── ir.h
│       ├── ir_printer.h
│       └── ir_generator.h
├── src/
│   ├── main.c
│   ├── lexer/
│   │   ├── lexer.c
│   │   └── token.c
│   ├── parser/
│   │   └── parser.c
│   ├── ast/
│   │   └── ast.c
│   ├── semantic/
│   │   ├── symbol.c
│   │   ├── scope.c
│   │   ├── symbol_table.c
│   │   └── semantic.c
│   └── ir/
│       ├── ir.c
│       ├── ir_printer.c
│       └── ir_generator.c
└── tests/
    ├── README.md
    ├── public/
    ├── p06_public/
    ├── p07_public/
    ├── semantic_custom/
    ├── ir_custom/
    │   ├── README.md
    │   └── run_custom_tests.sh
    ├── public_p4/
    ├── public_p3/
    ├── ast_custom/
    ├── parser_custom/
    ├── lexer_public/
    ├── lexer_custom/
    ├── lexer_driver.c
    ├── symbol_unit.c
    ├── scope_unit.c
    ├── symbol_table_unit.c
    └── semantic_unit.c
```

Los módulos principales son:

- `include/lexer/` y `src/lexer/`: analizador léxico incremental.
- `include/parser/` y `src/parser/`: analizador sintáctico descendente recursivo.
- `include/ast/` y `src/ast/`: construcción, impresión y liberación del AST.
- `include/semantic/` y `src/semantic/`: tabla de símbolos, ámbitos y verificación semántica de tipos.
- `ir.h` e `ir.c`: representación, almacenamiento y administración de las instrucciones de código intermedio.
- `ir_printer.h` e `ir_printer.c`: impresión de la representación intermedia.
- `ir_generator.h` e `ir_generator.c`: traducción del AST a código intermedio.
- `src/main.c`: integración de los componentes del compilador.
- `tests/p07_public/`: pruebas públicas correspondientes a la Práctica 7.
- `tests/ir_custom/`: pruebas propias de generación de código intermedio.
- `tests/p06_public/`: pruebas públicas correspondientes a la Práctica 6.
- `tests/public/`: pruebas públicas heredadas de la Práctica 5.
- `tests/semantic_custom/`: pruebas propias del análisis semántico.
- `tests/*_unit.c`: pruebas unitarias de los módulos semánticos.
- `tests/lexer_public/`: pruebas de regresión del lexer.

## AST

Se conserva el Árbol de Sintaxis Abstracta desarrollado en las prácticas anteriores.

El AST representa:

- declaraciones de variables;
- inicializaciones;
- asignaciones;
- bloques;
- sentencias `print`;
- condicionales `if` y `else`;
- ciclos `while`;
- expresiones binarias y unarias;
- identificadores;
- literales enteros y booleanos.

La precedencia y asociatividad de las expresiones se mantienen.

El analizador semántico recorre el AST y determina los tipos de las expresiones antes de comenzar la generación de código intermedio.

Una vez que el programa ha sido validado, la función `ir_generate()` realiza un nuevo recorrido del AST para generar las instrucciones correspondientes.

Durante este recorrido se utilizan las funciones `generate_statement()` y `generate_expression()` para traducir las sentencias y expresiones del programa.

No fue necesario modificar la estructura de los nodos del AST para realizar la generación de código intermedio.

## Verificación de tipos

MiniC utiliza dos tipos principales:

- `int`: números enteros.
- `bool`: valores booleanos.

También se conservan los tipos internos:

- `TYPE_ERROR`: indica que una expresión contiene un error semántico.
- `TYPE_UNKNOWN`: representa un tipo que todavía no se ha determinado.

Las reglas implementadas son:

| Construcción | Regla |
|---|---|
| Literal entero | Produce `int` |
| Literal booleano | Produce `bool` |
| Identificador | Utiliza el tipo de su declaración visible |
| `+`, `-`, `*`, `/` | Requieren `int` y producen `int` |
| Negativo unario `-` | Requiere `int` y produce `int` |
| `<`, `<=`, `>`, `>=` | Requieren `int` y producen `bool` |
| `==`, `!=` | Requieren operandos del mismo tipo y producen `bool` |
| `&&`, `\|\|` | Requieren `bool` y producen `bool` |
| Inicialización | El tipo de la expresión debe coincidir con el declarado |
| Asignación | El tipo de la expresión debe coincidir con el de la variable |
| `if` y `while` | La condición debe ser `bool` |
| `print` | Acepta expresiones `int` y `bool` |

No se realizan conversiones implícitas entre `int` y `bool`.

Por ejemplo:

```c
int x = 5;
bool activo = true;

x = x + 2;

if (activo) {
    print(x);
}
```

es semánticamente correcto y permite generar código intermedio.

En cambio:

```c
int x = true;
x = false;
```

produce errores porque se intenta utilizar un valor booleano donde se requiere un entero.

Cuando una expresión contiene un error, se propaga `TYPE_ERROR` para evitar diagnósticos adicionales causados por el mismo problema.

El analizador continúa revisando las demás expresiones y sentencias para detectar errores independientes.

La generación de código intermedio únicamente se realiza cuando el programa supera correctamente el análisis léxico, sintáctico y semántico.

Para representar los tipos dentro de la IR se utilizan `IR_INT` e `IR_BOOL`, definidos en la infraestructura proporcionada.

## Posición de los nodos

Cada nodo del AST conserva la línea y columna correspondientes a su posición en el programa.

Esta información se utiliza para reportar errores léxicos, sintácticos y semánticos.

Los diagnósticos indican la ubicación, la operación involucrada y los tipos esperados y encontrados cuando corresponde.

La generación de código intermedio conserva el orden de las declaraciones, sentencias y expresiones representadas en el AST.

## Listas dinámicas

Se conservan las listas dinámicas de sentencias implementadas en la Práctica 4.

Los nodos `Program` y `Block` utilizan `ASTNodeList` para almacenar sus sentencias.

Los ámbitos de la tabla de símbolos también utilizan arreglos dinámicos.

La infraestructura de código intermedio utiliza almacenamiento dinámico para administrar las variables internas, los temporales y las instrucciones generadas.

No se establece un límite fijo pequeño para la cantidad de declaraciones, sentencias o instrucciones.

## Representación intermedia

La representación intermedia se almacena mediante la estructura `IRProgram`,
que administra las variables internas, los temporales y las instrucciones
generadas durante el recorrido del AST.

Las principales estructuras utilizadas son:

| Estructura | Descripción |
|---|---|
| `IRProgram` | Almacena los metadatos y las instrucciones de la IR. |
| `IROperand` | Representa literales enteros, booleanos, variables internas y temporales. |
| `IRInstruction` | Representa una instrucción mediante su operación, destino, operandos o etiqueta. |
| `IRGenerator` | Contiene el programa de IR y la tabla de símbolos auxiliar del generador. |

Para identificar las operaciones se utiliza la enumeración `IROpcode`,
mientras que `IROperandKind` permite distinguir las clases de operandos.

Se utilizan tres contadores independientes:

- `variable_count`: identifica las variables internas;
- `temporary_count`: identifica los temporales;
- `label_count`: identifica las etiquetas.

Los contadores comienzan en cero y sus identificadores no se reutilizan
durante la generación de código intermedio.

Las variables se numeran según el orden de sus declaraciones dentro del AST,
mientras que los temporales y las etiquetas se numeran conforme se generan.

La función `ir_emit()` valida y almacena las instrucciones dentro de
`IRProgram`, permitiendo construir la representación intermedia completa
antes de imprimirla.

## Propiedad de memoria

Se conserva el manejo de memoria desarrollado en las prácticas anteriores.

La propiedad de las estructuras se organiza de la siguiente manera:

- cada nodo del AST es propietario de sus hijos;
- la raíz es propietaria de todo el árbol;
- la tabla de símbolos administra sus símbolos y ámbitos;
- cada símbolo conserva una copia propia del nombre del identificador;
- las referencias de los símbolos hacia el AST no transfieren su propiedad;
- el analizador semántico y el generador de IR utilizan sus propias tablas de símbolos;
- el generador de IR no libera directamente los nodos del AST;
- la estructura `IRProgram` administra las variables internas, los temporales y las instrucciones generadas;
- los literales enteros se copian al almacenar las instrucciones correspondientes en la IR.

La función `ast_destroy()` libera recursivamente el árbol completo.

La tabla de símbolos se libera mediante sus funciones de destrucción.

La función `ir_destroy()` libera la memoria utilizada por la representación intermedia.

Si ocurre un error durante la generación de código intermedio, se liberan los recursos utilizados y no se imprime una representación intermedia incompleta.

## Impresión

El compilador no imprime tokens, el AST ni la tabla de símbolos durante la ejecución normal.

Si el programa es válido, la salida contiene únicamente la representación intermedia, organizada en dos secciones:

- `.variables`: contiene las variables internas y sus respectivos tipos.
- `.code`: contiene las instrucciones generadas.

La representación intermedia utiliza:

| Elemento | Representación |
|---|---|
| Variable interna | `v0`, `v1`, `v2`, ... |
| Temporal | `t0`, `t1`, `t2`, ... |
| Etiqueta | `L0`, `L1`, `L2`, ... |
| Salto incondicional | `goto L0` |
| Salto condicional | `ifFalse t0 goto L0` |
| Impresión | `print v0` |

Cada declaración recibe un identificador interno único, incluso cuando existen variables con el mismo nombre en diferentes ámbitos.

Para esto se agregó el campo `ir_id` a la estructura `Symbol`, permitiendo relacionar los identificadores de MiniC con las variables internas de la IR.

La generación de código intermedio contempla:

- expresiones aritméticas;
- expresiones relacionales y de igualdad;
- operadores lógicos;
- negativo unario;
- declaraciones con y sin inicialización;
- asignaciones;
- sentencias `print`;
- bloques y sombreado de variables;
- condicionales `if` y `else`;
- ciclos `while`.

Las declaraciones sin inicializador se registran en `.variables`, pero no generan una instrucción de asignación.

Las inicializaciones se generan en el lugar correspondiente dentro del flujo de control del programa.

Las expresiones se traducen respetando su precedencia, asociatividad y orden de evaluación.

Los operadores `&&` y `||` utilizan etiquetas y saltos para respetar el cortocircuito, evitando que el operando derecho sea alcanzado cuando no es necesario.

Los ciclos `while` generan un salto hacia el inicio de su condición, permitiendo que esta se vuelva a evaluar en cada iteración.

Por ejemplo, el programa:

```c
int x = 5;
bool activo = true;

x = x + 2;

if (activo) {
    print(x);
}
```

genera la siguiente representación intermedia:

```text
.variables
v0 int
v1 bool
.code
v0 = 5
v1 = true
t0 = v0 + 2
v0 = t0
ifFalse v1 goto L0
print v0
L0:
```

La función `ir_write()` se encarga de imprimir la representación intermedia una vez que se ha generado correctamente.

Si se detecta un error léxico, sintáctico o semántico, los diagnósticos se envían a `stderr` y no se imprime código intermedio.

El mensaje `Programa semanticamente correcto.` utilizado en la Práctica 6 fue eliminado de la salida normal del compilador.

La función `ast_print()` se conserva para pruebas y depuración.

## Compilación

Desde la raíz del proyecto ejecutar:

```text
make clean
make
```

Se genera el ejecutable:

```text
minic
```

La compilación utiliza:

```text
-std=c11 -Wall -Wextra -Wpedantic
```

El `Makefile` incluye los módulos del lexer, parser, AST, analizador semántico y generación de código intermedio.

Para ejecutar los conjuntos de pruebas se requiere Bash y Python 3.

Para eliminar los archivos generados:

```text
make clean
```

## Ejecución

El programa recibe como argumento un archivo fuente MiniC:

```text
./minic programa.mc
```

Si el archivo es válido, se imprime únicamente la representación intermedia en `stdout`.

El análisis semántico únicamente se ejecuta cuando el programa supera las validaciones léxicas y sintácticas.

La generación de código intermedio únicamente se realiza cuando el análisis semántico finaliza correctamente.

Si existen errores léxicos, sintácticos o semánticos:

- `stdout` permanece vacío;
- los diagnósticos se escriben en `stderr`;
- no se genera ni se imprime código intermedio;
- se liberan los recursos utilizados;
- el programa termina con un código distinto de cero.

Los códigos de salida utilizados son:

- `0`: programa válido y representación intermedia impresa correctamente;
- `1`: programa con errores léxicos, sintácticos o semánticos;
- `2`: error de uso, apertura del archivo, fallo interno o error de escritura.

La representación intermedia se construye completamente en memoria antes de comenzar su impresión. Si ocurre un fallo de escritura, se reporta el error y el programa termina con código `2`.

## Pruebas

Las pruebas públicas de la Práctica 7 pueden ejecutarse mediante:

```text
make test-p07-public
```

Las pruebas propias de generación de código intermedio pueden ejecutarse mediante:

```text
make test-ir-custom
```

Las pruebas públicas de la Práctica 6 pueden ejecutarse mediante:

```text
make test-p06-public
```

Las pruebas heredadas de la Práctica 5 pueden ejecutarse mediante:

```text
make test
```

Las pruebas de regresión del lexer:

```text
make test-lexer
```

Las pruebas unitarias de los módulos semánticos:

```text
make test-unit
```

Las pruebas propias del análisis semántico:

```text
make test-semantic-custom
```

El comando:

```text
make test-all
```

incluye todos estos conjuntos de pruebas.

Los resultados obtenidos son:

```text
Pruebas públicas P07:         30/30
Pruebas propias de IR:          5/5
Pruebas públicas P06:         24/24
Pruebas públicas P05:         24/24
Pruebas de regresión lexer:   23/23
Pruebas unitarias:              4/4
Pruebas propias semánticas:     7/7
-----------------------------------
Total:                      117/117
```

Todos los conjuntos incluidos en `make test-all` finalizaron correctamente,
sin pruebas fallidas.

Las pruebas públicas de P07 verifican:

- programas vacíos y bloques vacíos;
- declaraciones con y sin inicialización;
- literales enteros y booleanos;
- operaciones aritméticas;
- operadores relacionales y de igualdad;
- asignaciones;
- ámbitos y shadowing;
- condicionales `if` y `else`;
- ciclos `while`;
- estructuras de control anidadas;
- inicializaciones dentro de ciclos;
- cortocircuito de operadores lógicos;
- orden de evaluación de expresiones;
- formato y determinismo de la representación intermedia;
- ausencia de código intermedio cuando existen errores.

Las pruebas propias de generación de código intermedio verifican:

- visibilidad de las variables antes y después de una declaración interna;
- variables independientes en las ramas de un condicional;
- cortocircuito de operadores lógicos anidados;
- declaraciones e inicializaciones dentro de ciclos;
- ausencia de código intermedio parcial cuando existe un error semántico.

Las propiedades esperadas de las pruebas públicas se encuentran en:

```text
tests/p07_public/esperados/CASOS.md
```

Los controles automáticos de las pruebas públicas verifican el formato, los canales de salida, las referencias básicas y el determinismo de la representación intermedia.

Estos controles no garantizan por sí solos que la traducción sea correcta, por lo que se complementaron con la revisión de las instrucciones generadas y las pruebas propias.

### Compatibilidad con pruebas anteriores

Se conservaron las pruebas correspondientes a las prácticas anteriores.

Los ejecutores de las pruebas públicas de P05 y P06, así como las pruebas propias del análisis semántico, fueron adaptados para aceptar la representación intermedia en lugar del mensaje de éxito utilizado anteriormente.

También se actualizaron los resultados esperados de los casos que originalmente no contemplaban la verificación de tipos:

- `p20_types_deferred`, de las pruebas públicas de P05.
- `tipos_pospuestos_p06`, de las pruebas semánticas propias de P05, identificado ahora como `tipos_incompatibles`.

Estos programas deben rechazarse debido a las reglas semánticas incorporadas desde la Práctica 6.

Con estas modificaciones, todas las suites incluidas en `make test-all` pueden ejecutarse utilizando la implementación actual del compilador.

## Pruebas de memoria

La implementación fue revisada mediante Valgrind.

Para realizar estas pruebas se compiló el proyecto con información de depuración:

```text
make clean
make CFLAGS="-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude"
```

Los comandos utilizados fueron:

```text
valgrind --leak-check=full \
         --show-leak-kinds=all \
         ./minic tests/p07_public/casos/16_control_anidado.mc
```

```text
valgrind --leak-check=full \
         --show-leak-kinds=all \
         ./minic tests/p07_public/casos/21_logicos_anidados.mc
```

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

No se detectaron fugas ni errores de memoria en los programas probados, tanto en entradas válidas como en entradas con errores semánticos.

## Alcance y limitaciones

La implementación cumple con el alcance establecido para la Práctica 7.

En esta versión del compilador:

- no se ejecutan los programas MiniC;
- no se implementa un intérprete ni una máquina virtual;
- no se genera código ensamblador;
- no se realiza asignación de registros;
- no se construye explícitamente un grafo de flujo de control;
- no se realizan optimizaciones sobre la IR;
- no se realiza un análisis de inicialización definida;
- no se comprueban errores de ejecución como la división entre cero
  o la terminación de los ciclos.

La representación intermedia generada podrá utilizarse en las siguientes
etapas del compilador.

## Importante

- Se conservan las funcionalidades desarrolladas hasta la Práctica 6.
- La generación de código intermedio se realiza recorriendo el AST.
- La IR únicamente se genera cuando el programa es léxica, sintáctica y semánticamente correcto.
- Se utiliza la tabla de símbolos para relacionar las declaraciones con sus variables internas.
- Cada declaración recibe un identificador interno único.
- Se respetan los ámbitos anidados y el shadowing.
- Las declaraciones sin inicializador no reciben valores por defecto.
- Se mantiene la precedencia, asociatividad y orden de evaluación de las expresiones.
- Los operadores lógicos respetan el cortocircuito mediante etiquetas y saltos.
- Las condiciones de los ciclos se vuelven a evaluar en cada iteración dentro de la IR.
- No se realizan conversiones implícitas entre `int` y `bool`.
- Se conserva la detección de errores semánticos independientes.
- No se realizan optimizaciones sobre el código intermedio.
- No se ejecutan las instrucciones generadas ni el programa MiniC.
- La representación intermedia se genera completamente en memoria antes de imprimirse.
- Los recursos del AST, las tablas de símbolos y la representación intermedia se liberan independientemente.
- La salida de un programa válido contiene exclusivamente las secciones `.variables` y `.code`.
- Los diagnósticos se escriben en `stderr`.

Antes de generar el archivo ZIP de entrega se recomienda ejecutar:

```text
make clean
make
make test-all
make clean
find tests -type d -name '__pycache__' -prune -exec rm -rf {} +
```

Esto permite comprobar las pruebas de la implementación actual y eliminar
los ejecutables y archivos temporales generados durante la compilación
y ejecución de las pruebas.

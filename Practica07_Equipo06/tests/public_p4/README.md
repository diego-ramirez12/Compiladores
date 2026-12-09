# Pruebas públicas — Práctica 4

Estas pruebas comprueban una parte mínima de la especificación. No sustituyen las
pruebas que cada equipo debe diseñar.

Este directorio conserva las 12 pruebas públicas de la Práctica 4 como
referencia de la construcción e impresión del AST de MiniC.

Se mantienen las entradas y los resultados esperados originales.
## Ejecución

Desde la raíz del proyecto:

```text
sh tests/public_p4/run_public_tests.sh ./ruta/al/minic_p04
```

El ejecutor requiere un compilador compatible con el contrato
de salida de la Práctica 4.

La versión actual del compilador (P07) genera código intermedio
en lugar de imprimir el AST con el formato canónico, por lo que
sus resultados pueden diferir de los esperados en estas pruebas.

## Qué verifican

Para programas válidos se comprueba:

- código de salida cero;
- `stderr` vacío;
- coincidencia exacta de `stdout` con el formato canónico publicado.

Para programas inválidos se comprueba:

- código de salida distinto de cero;
- `stdout` vacío;
- al menos un diagnóstico en `stderr`.

El caso léxico incluido comprueba además que el token `ERROR` no se duplique por
sí mismo como un diagnóstico sintáctico.

## Alcance

El conjunto cubre programa vacío, declaraciones, inicializadores, asignación,
impresión, precedencia, negación, paréntesis, condicionales, ciclos, bloques y dos
clases de error. La evaluación puede utilizar otros casos que se encuentren dentro
de los requisitos publicados.

Si la organización de su proyecto es diferente, pueden copiar `tests/public_p4/` a
la ubicación equivalente o pasar al script la ruta correcta del ejecutable.

En la Práctica 4, los programas válidos producían la impresión canónica del AST.

En la Práctica 7, la salida normal del compilador corresponde a la representación
intermedia, organizada en las secciones `.variables` y `.code`.

Debido a los cambios en el contrato de salida y a la incorporación del análisis
semántico, las pruebas originales de P04 no forman parte de `make test`
ni de `make test-all`.

Este directorio se conserva como referencia y respaldo de las prácticas anteriores.


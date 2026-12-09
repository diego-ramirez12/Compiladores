# Pruebas propias — P07

Son cinco casos adicionales desarrollados para comprobar el comportamiento
del generador de código intermedio de la Práctica 7.

Estas pruebas complementan las pruebas públicas y permiten verificar
propiedades específicas de nuestra implementación.

## Uso

Desde la raíz del proyecto:

```bash
make test-ir-custom
```

También pueden ejecutarse directamente después de compilar el proyecto:

```bash
bash tests/ir_custom/run_custom_tests.sh ./minic
```

Se requiere un entorno con Bash, `mktemp`, `diff` y `grep`.

El ejecutor genera los programas MiniC y las traducciones esperadas
dentro de un directorio temporal, cuyos archivos se eliminan al
finalizar la ejecución.

## Casos de prueba

| Caso | Resultado esperado | Propósito |
|---|---|---|
| `shadowing_orden` | Válido | Verificar la visibilidad de los identificadores antes, durante y después del sombreado. |
| `variables_en_ramas` | Válido | Comprobar que las declaraciones de diferentes ramas tengan identificadores internos independientes. |
| `cortocircuito_anidado` | Válido | Verificar el orden de las instrucciones y los saltos en expresiones lógicas anidadas. |
| `declaracion_en_ciclo` | Válido | Comprobar la reevaluación de la condición, la ubicación de los inicializadores y las declaraciones sin inicializador. |
| `error_sin_ir_parcial` | Inválido | Verificar que un identificador no declarado impida la impresión de cualquier instrucción de IR. |

## Comprobación automática

Para los programas válidos se comprueba:

- código de salida `0`;
- `stderr` vacío;
- coincidencia exacta de la IR generada con la traducción esperada
  mediante `diff -u`.

Para el programa inválido se comprueba:

- código de salida distinto de cero;
- `stdout` vacío;
- presencia del diagnóstico correspondiente a la variable `ausente`
  no declarada.

El ejecutor devuelve `0` si todas las pruebas finalizan correctamente
y `1` si alguna de ellas falla.

## Resultados

```text
[OK] shadowing_orden
[OK] variables_en_ramas
[OK] cortocircuito_anidado
[OK] declaracion_en_ciclo
[OK] error_sin_ir_parcial
Aprobadas: 5 | Fallidas: 0
```

## Alcance y límites

A diferencia de las pruebas públicas de P07, estas pruebas comparan
la traducción completa con la salida esperada de nuestra implementación.

Por esta razón, una traducción equivalente que utilice otros temporales
o etiquetas podría no coincidir con los resultados esperados.

Estas pruebas no ejecutan las instrucciones de la IR ni comprueban
todos los posibles programas MiniC. Complementan las pruebas públicas,
la revisión del código y las pruebas de memoria.

Este conjunto forma parte de la ejecución conjunta mediante:

```bash
make test-all
```
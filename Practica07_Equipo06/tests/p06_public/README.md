# Pruebas públicas de P06 (Regresión en P07)

Se conservan las 24 pruebas públicas de la Práctica 6, adaptadas al
contrato de salida de la Práctica 7 para verificar que se mantengan
las reglas semánticas y la compatibilidad de tipos.

Desde la raíz del proyecto ejecuten:

```bash
bash tests/p06_public/ejecutar_pruebas.sh ./minic
```

También pueden ejecutarse mediante:

```bash
make test-p06-public
```

La ruta puede contener espacios. El ejecutor no compila.
Se requiere un entorno con Bash, `timeout`, `python3` y `mktemp`.

`cases.txt` relaciona entrada y resultado (valid/invalid). Cada caso tiene su
objetivo y expectativas en `esperados/CASOS.md`. Líneas desde 1, columnas desde 0.

## Comprobación automática

- Válido: código 0, stdout con una representación intermedia estructuralmente
  válida y stderr vacío.
- Inválido: código no cero, stdout vacío y stderr no vacío.
- Se muestran los diagnósticos inválidos para revisión humana.
- No se cuentan líneas de stderr: un diagnóstico puede ocupar varias líneas.
- No se exige coincidencia textual de diagnósticos ni un código no cero concreto.

Para comprobar el formato de la representación intermedia se utiliza
el validador incorporado en la Práctica 7:

```text
tests/p07_public/validar_ir.py
```

El archivo `esperados/programa_correcto.out` se conserva como referencia
del contrato de salida original de P06, pero ya no se utiliza para
comparar la salida de los programas válidos.

La revisión humana debe comprobar causas, posiciones, tipos, errores
independientes y ausencia de cascadas según CASOS.md y PDF.
Aceptar o rechazar por sí solo no acredita la comprobación semántica.

La validación estructural de la IR tampoco garantiza la correctitud
de la traducción.

Cada ejecución tiene un límite operativo de 5 segundos. TIMEOUT_S permite
ajustarlo, por ejemplo:

```bash
TIMEOUT_S=20 bash tests/p06_public/ejecutar_pruebas.sh ./minic
```

Ese límite no es un requisito académico de rendimiento.
Un timeout se reporta como problema de ejecución, no como rechazo válido.
Bash no permite distinguir de forma general un código alto elegido por
el programa de una terminación por señal; revisen cualquier mensaje
de aborto, segmentación o fallo de lanzamiento. Esos problemas nunca
cuentan como diagnósticos semánticos correctos, aunque pasen el contrato mínimo.

El script devuelve 0 si pasan los contratos automáticos, 1 si hay fallos
observados y 2 si no puede prepararse. No determina una calificación.

Estas pruebas se utilizan como regresión del análisis semántico y forman
parte de la ejecución conjunta mediante `make test-all`.
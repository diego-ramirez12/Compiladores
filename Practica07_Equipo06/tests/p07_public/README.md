# Pruebas públicas P07

30 casos: 24 válidos y 6 inválidos. Expectativas en `esperados/CASOS.md`.
`casos.json` contiene solo estado, tipos de declaraciones en orden y si se
espera una sección de instrucciones vacía.

Desde la raíz del proyecto, en WSL/Linux:

```bash
bash tests/p07_public/ejecutar_pruebas.sh ./minic
```

También pueden ejecutarse mediante:

```bash
make test-p07-public
```

Opcionalmente conservar salidas en un directorio NUEVO:

```bash
bash tests/p07_public/ejecutar_pruebas.sh ./minic --guardar evidencia-p07
```

El directorio debe no existir; no se sobrescriben evidencias. El ejecutor no
compila ni cambia fuentes. Requiere Python 3 estándar y Bash, no bibliotecas.
Código del ejecutor: 0 si pasan controles, 1 si alguno falla, 2 para uso incorrecto.
Los casos inválidos admiten cualquier estado normal no cero (incluidos 124 y 255).
Una señal o timeout no cuenta como rechazo correcto. El límite de 10 segundos
por ejecución es operativo, NO una regla académica: ajustar `--timeout 30`
si hace falta.

## Alcance automático

- Canales y estados.
- Formato de encabezados, metadatos e instrucciones.
- Cantidad y orden de tipos de variables esperados para cada caso.
- Variables referenciadas registradas.
- Etiquetas únicas y destinos definidos.
- Cada temporal leído tiene alguna definición en el texto.
- Dos ejecuciones idénticas para cada caso válido.
- Ausencia de instrucciones para casos vacíos y declaraciones sin inicializador.

NO verifica tipos de instrucciones, definición de temporales en cada camino,
equivalencia con MiniC, orden de evaluación, cantidad correcta de operaciones,
cortocircuito, colocación de inicializadores ni contenido de diagnósticos.
Una IR incorrecta puede pasar todos estos controles. Revisar `CASOS.md`
y agregar pruebas propias. No se comparan las traducciones completas con `diff`.

Para inspeccionar un archivo IR sin compilar:

```bash
python3 tests/p07_public/validar_ir.py salida.ir
```

No se implementa ni se exige una máquina virtual. Los scripts no son código
que deban integrar al compilador. Los límites de enteros de C no se aplican
por convertir literales durante esta comprobación: se revisan como texto.
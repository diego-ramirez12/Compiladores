# Expectativas de las pruebas P07

El PDF es la especificación. Estas propiedades complementan los controles automáticos.
Válido: código 0, stderr vacío, stdout con IR. Inválido: código no cero,
stdout vacío y diagnóstico en stderr. No se impone redacción literal del diagnóstico.
En errores, verificar causas, ubicaciones y ausencia de cascadas conforme a P06.
En válidos, no exigir una numeración idéntica de temporales/etiquetas a otra solución.

| Archivo | Estado | Propiedad que se debe revisar |
|---|---|---|
| 01_vacio.mc | Válido | Solo los dos encabezados. |
| 02_comentarios.mc | Válido | Solo los dos encabezados. |
| 03_bloques_vacios.mc | Válido | Solo los dos encabezados. |
| 04_sin_inicializador.mc | Válido | Registrar v0 int y v1 bool; ninguna asignación ni valor por defecto. |
| 05_literales.mc | Válido | Tres impresiones con sus valores y tipos, sin ejecución. |
| 06_aritmetica.mc | Válido | Precedencia, asociación izquierda de resta/división, dos negativos; conservar operaciones. |
| 07_relaciones.mc | Válido | Cada una de las cuatro comparaciones produce bool. |
| 08_igualdad.mc | Válido | Igualdad y diferencia de ambos tipos, sin conversiones. |
| 09_asignacion.mc | Válido | Ambos usos de x leen el valor anterior a la asignación; no sobrescribirlo anticipadamente. |
| 10_shadowing.mc | Válido | La impresión interior usa v1; la exterior v0. |
| 11_hermanos.mc | Válido | Dos declaraciones distintas, v0 y v1; no reutilizar identidad. |
| 12_if.mc | Válido | La rama falsa omite print(x); ambos caminos alcanzan print(0). |
| 13_if_else.mc | Válido | Caminos excluyentes; no eliminar ramas aunque condición sea conocida. |
| 14_while.mc | Válido | Salto de regreso antes de recalcular x < 3; salida cuando es falsa. |
| 15_inicializador_en_ciclo.mc | Válido | Metadato v1 único e inicialización dentro del cuerpo, después de la condición. |
| 16_control_anidado.mc | Válido | Etiquetas sin colisiones; ciclos y ramas terminan en su destino correspondiente. |
| 17_and_valor.mc | Válido | Evaluación derecha condicionada a izquierda true; resultado definido en ambas rutas. |
| 18_or_valor.mc | Válido | La ruta izquierda true omite la evaluación derecha; print recibe bool. |
| 19_and_division.mc | Válido | Conservar división, pero colocarla después del salto que puede omitir el operando derecho. |
| 20_or_division.mc | Válido | Conservar división en ruta derecha; la izquierda true la omite. |
| 21_logicos_anidados.mc | Válido | Conservar anidamiento, asignación, condición e igualdad; temporales definidos en cada ruta. |
| 22_condicion_logica_ciclo.mc | Válido | Repetir toda la condición y sus saltos de cortocircuito en cada iteración. |
| 23_autoinicializador.mc | Válido | El inicializador interior lee v1, no v0. No rechazar ni asignar cero; no exigir valor ejecutado. |
| 24_orden_evaluacion.mc | Válido | La división izquierda debe preceder a la derecha; no plegar constantes. |
| 25_error_lexico.mc | Inválido | Diagnóstico léxico por @; sin IR. |
| 26_error_sintactico.mc | Inválido | Diagnóstico sintáctico por expresión ausente; sin IR. |
| 27_error_tipos.mc | Inválido | Incompatibilidad de inicialización int/bool; sin IR. |
| 28_error_cortocircuito.mc | Inválido | Un uso no declarado, sin incompatibilidad derivada; sin IR. |
| 29_error_duplicado.mc | Inválido | Redeclaración; conservar símbolo previo y no agregar incompatibilidad usando su tipo; sin IR. |
| 30_error_independientes.mc | Inválido | Dos errores independientes (+ y * interiores); no error del + exterior; sin IR. |

La suite automática no ejecuta MiniC, no detecta todas las instrucciones omitidas
ni demuestra equivalencia. Deben trazarse los caminos posibles, el orden de las
operaciones y la identidad de cada uso. La tabla no define resultados de ejecución
para variables sin inicializar o divisiones entre cero.

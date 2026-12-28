# Auditoría MPL-P03

## Decisión

No puede montarse. Hay candidatos de watchdog y supervisor. Falta la lógica combinada, el origen del pulso de audio y la integración con P02 y P04.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| P3-1 | Pendiente de documentación | La lógica de cinco condiciones no tiene esquema ni referencias | Prompt MPL-P03 | El estado seguro no está cableado | Diseñar esa lógica cuando P05 fije raíles |
| P3-2 | Pendiente de medición | El corte menor de 50 ms no está medido | Plan maestro | El objetivo sigue abierto | Medir desde la pérdida de progreso hasta la apertura |
| P3-3 | Verificado documentalmente | TPS3430 tiene dos ajustes de la tabla consultada con tWDU máximo por debajo de 50 ms: 31,625 ms y 12,65 ms | SBVS366A, tabla de temporización | Esos ajustes pueden cumplir 50 ms si el pulso respeta la ventana | Descartar los ajustes cuyo máximo supera 50 ms |
| P3-4 | Verificado documentalmente | TPS389033 vigila un umbral negativo de 3,17 V | SLVSD65A | Sirve solo si el raíl vigilado es 3,3 V | Confirmar el raíl antes de elegir la variante |
| P3-5 | Error importante | Un watchdog alimentado por un GPIO libre no demuestra progreso de audio | Plan maestro | Un bucle de software podría mantener la salida | Derivar el pulso del camino de audio |
| P3-6 | Mejora | Dejar puntos de prueba en WDI, WDO, RESET y EN | Prompt de auditoría | Permite medir el corte | Incluirlos en el banco |

## Qué no queda demostrado

No hay tiempo de corte, ni prueba de mute, ni caída de tensión.

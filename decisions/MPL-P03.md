# Decisiones MPL-P03

Fecha: 2026-12-28.

## D-P03-01. Prioridad

La habilitación la decide el hardware. El software no puede anular mute, watchdog, supervisor ni el fallo de P04.

## D-P03-02. Watchdog

TPS3430 es candidato. De la tabla consultada, solo los ajustes con tWDU máximo de 31,625 ms y 12,65 ms quedan por debajo de 50 ms. No es compra cerrada.

## D-P03-03. Supervisor

TPS3890 es candidato. La variante se elige cuando P05 fije el raíl vigilado.

## D-P03-04. Estado seguro

Sin todas las condiciones, el amplificador queda apagado y P04 abierto.

## D-P03-05. Progreso

El pulso del watchdog sale del progreso real de audio.

# Decisiones de firmware

Fecha: 2026-12-28.

## D-FW-01. Orden

Se implementan primero el generador y el emisor RTP, después el receptor. La mezcla y el limitador de banco quedan detrás del receptor.

## D-FW-02. Red

Grupo, puerto, payload type y SSRC no se fijan en el código. Se pasan como argumento hasta publicarlos.

## D-FW-03. Alcance actual

Quedan fuera, por ahora, FPGA, ASRC adaptativo, ALSA, watchdog físico e interfaz de control.

## D-FW-04. Prueba

La prueba local usa loopback. Esa prueba no sustituye la puerta A por Ethernet.

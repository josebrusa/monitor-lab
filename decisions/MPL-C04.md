# Decisiones MPL-C04

Fecha: 2026-12-28.

## D-C04-01. Procesador

El procesador del Core no se elige en C04. Un Linux de banco puede generar señales mientras Ultranet sigue en investigación.

## D-C04-02. Formato

La emisión sigue RTP L24, 48 kHz, 16 canales, 24 muestras por paquete y timestamp derivado de la captura.

## D-C04-03. Fuentes

Generador interno y captura Ultranet comparten el mismo emisor. La captura inválida detiene el audio válido.

## D-C04-04. Software

El generador, el emisor y el receptor de banco están en `firmware/`. Grupo, puerto y payload type siguen sin publicar y se pasan como argumento.

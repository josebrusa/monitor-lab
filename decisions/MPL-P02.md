# Decisiones MPL-P02

Fecha: 2026-12-28.

## D-P02-01. Amplificador

TPA6132A2 sigue como candidato del plan maestro. No es compra cerrada.

## D-P02-02. Atenuación

La salida de línea del PCM5102A se atenúa antes del TPA6132A2. La conexión directa queda descartada por el rango de entrada de SLOS597B.

## D-P02-03. Volumen

El volumen es un potenciómetro analógico estéreo. No pasa por GPIO ni por ADC.

## D-P02-04. Cargas

Las pruebas usan cargas artificiales de 16, 32 y 250 ohm en ambos canales. No se conectan auriculares.

## D-P02-05. Valores

Atenuación, valor del potenciómetro y ganancia no se fijan hasta calcular tolerancias y carga real.

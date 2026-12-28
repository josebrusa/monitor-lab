# Decisiones MPL-C02

Fecha: 2026-12-28.

## D-C02-01. FPGA

La FPGA permanece en la arquitectura. No se sustituye por microcontrolador.

## D-C02-02. MKR Vidor 4000

Sigue siendo la referencia del plan maestro. Arduino la documenta como End of Life. No es compra aprobada.

## D-C02-03. Comparación

DE10-Lite se registra como comparación de banco por recursos y GPIO a 3,3 V. No es selección de producción.

## D-C02-04. Extracción

C02 extrae 16 muestras alineadas antes de mezclar. El mezclador estéreo de UltranetReceiver no forma parte del Core.

## D-C02-05. Código externo

No se reutiliza el HDL de UltranetReceiver mientras no exista licencia.

## D-C02-06. Pines

No se cierran pines de entrada ni de salida hacia C03.

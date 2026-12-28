# Decisiones MPL-C02

Fecha: 2026-12-28.

## D-C02-01. FPGA

La FPGA permanece en la arquitectura. No se sustituye por microcontrolador.

## D-C02-02. MKR Vidor 4000

Sigue siendo la referencia del plan maestro. Arduino la documenta como End of Life. No es compra aprobada.

## D-C02-03. FPGA de banco

DE10-Lite, referencia Terasic P0466, es la FPGA de banco. Altera la lista en producción, el dispositivo es 10M50DAF484C7G y el GPIO de expansión es 3,3 V LVTTL. No es selección de producción. La herramienta publicada para esta placa es Quartus Prime 16.0.2. Los pines de C01 y C03 siguen sin asignar.

## D-C02-04. Extracción

C02 extrae 16 muestras alineadas antes de mezclar. El mezclador estéreo de UltranetReceiver no forma parte del Core.

## D-C02-05. Código externo

No se reutiliza el HDL de UltranetReceiver mientras no exista licencia.

## D-C02-06. Pines

No se cierran pines de entrada ni de salida hacia C03.

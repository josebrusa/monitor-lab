# Auditoría MPL-C02

Revisión del diseño conceptual de MPL-C02. No hay síntesis ni captura.

## Decisión

No puede montarse. C01 no ha medido la señal de entrada. DE10-Lite queda elegida para banco y no tiene síntesis ni pines.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| C2-1 | Error crítico | La entrada de C01 tiene línea base de contactos y no tiene niveles ni frecuencia medidos | MPL-C01 | Un pin FPGA asignado ahora sería supuesto | Esperar C01-T2 a C01-T4 |
| C2-2 | Error crítico | UltranetReceiver no tiene licencia y mezcla a estéreo | API GitHub; Readme.md; plan maestro | Copiar ese HDL no está autorizado y además mezcla antes de extraer | Escribir extracción propia de 16 muestras |
| C2-3 | Pendiente de documentación | MKR Vidor 4000 está en fin de vida | Página Arduino MKR Vidor 4000 | No sirve como compra de producción | Mantenerla como referencia |
| C2-4 | Pendiente de documentación | No hay informe de recursos del decodificador | Prompt MPL-C02 | No se puede afirmar margen de lógica | Sintetizar cuando exista el formato medido |
| C2-5 | Verificado documentalmente | Cyclone 10CL016 en Vidor: 16K LE, 504 kB RAM, I/O 3,3 V | Hoja ABX00022 | Base de la referencia | No tratarla como selección |
| C2-6 | Verificado documentalmente | DE10-Lite: 10M50, GPIO 3,3 V LVTTL, relojes de 50 MHz, placa en producción | Manual DE10-Lite, tabla 3-7; página Altera | FPGA de banco | No asignar pines de C01 hasta la medida |
| C2-7 | Mejora | Sacar contador, validez y error en puntos de prueba | Plan maestro, puerta B | Permite ver alineación 8/9 sin host | Incluirlos en la placa de banco elegida |

## Qué no queda demostrado

No hay alineación de canales, ni latencia FPGA, ni consumo.

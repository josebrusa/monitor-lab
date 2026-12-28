# MPL-C02 — FPGA y decodificación Ultranet

Contrato: plan maestro MPL v2.0 y prompt MPL-C02. Diseño conceptual y verificación documental. No hay bitstream, ni montaje, ni captura.

## 1. Alcance

Evaluar una FPGA comercial, recibir las dos salidas de C01, extraer 16 muestras alineadas y entregarlas a C03 con contador, sincronización y errores.

Queda fuera: mezcla estéreo, S/PDIF como salida de producto, sustitución de la FPGA por Arduino, ESP32 o Pico, y reutilizar el HDL de UltranetReceiver.

## 2. Comparación de placas

| Criterio | MKR Vidor 4000 | DE10-Lite |
|---|---|---|
| Papel | Referencia del plan maestro | FPGA de banco |
| FPGA | Intel Cyclone 10CL016 | MAX 10 10M50DAF484C7G |
| Recursos publicados | 16K elementos lógicos, 504 kB RAM embebida, 56 multiplicadores 18x18 | 50K elementos lógicos, 1.638 Kbit memoria M9K, 144 multiplicadores 18x18, 4 PLL |
| Memoria externa | 8 MB SDRAM, 2 MB flash QSPI | 64 MB SDRAM |
| Reloj de placa | 48 MHz, hasta 200 MHz según la hoja Arduino | Dos relojes de 50 MHz |
| E/S | 3,3 V | GPIO de expansión 3,3 V LVTTL, tabla 3-7 |
| Programación | Quartus Prime, según Arduino | USB-Blaster en placa, Quartus |
| Estado comercial | Arduino documenta la placa como End of Life | Altera lista la placa en producción. Referencia P0466 |
| Encaje | Usada por UltranetReceiver. No obliga a elegirla | Más lógica y memoria para FIFO y depuración de banco |

Ninguna de las dos es la FPGA de producción. El plan maestro dice que MKR Vidor 4000 es referencia, no compra aprobada. DE10-Lite queda elegida para el banco, decisión D-C02-03. Altera publica 140 USD en DigiKey para P0466. Ese dato no es cotización ni stock del pedido. El presupuesto del frontal sigue pendiente. La placa se alimenta a 5 V. El GPIO de señal es 3,3 V.

La síntesis de recursos para este decodificador no se ha hecho. No se declara que 16K elementos basten o no basten.

## 3. Esquema de bloques

```text
C01 flujo A ----+
C01 flujo B ----+--> recuperación de reloj
                     |
                     v
              extracción de 8 + 8 muestras
                     |
                     v
              alineación del mismo instante
                     |
                     +--> contador de muestras
                     +--> estado de sincronización
                     +--> errores y desbordamiento
                     |
                     v
                   FIFO
                     |
                     v
                   C03
```

Reloj, reset y programación pertenecen a la placa que se elija después. No se asignan pines mientras C01 no cierre niveles y C03 no cierre el enlace.

## 4. Función lógica exigida

- Extraer las 16 muestras antes de cualquier mezcla.
- Alinear los dos grupos de ocho del mismo instante, en especial los canales 8 y 9.
- Generar un contador de muestras derivado del reloj recuperado.
- Marcar sincronización válida solo cuando ambos grupos y el contador son coherentes.
- Contar errores de trama, pérdida de reloj y desbordamiento de FIFO.
- Si la entrada deja de ser válida, C03 recibe estado inválido. No se rellenan muestras antiguas.

La descripción comunitaria de dos flujos tipo AES3 a 192 kHz es hipótesis de C01. El decodificador no se escribe contra esa hipótesis como si fuera norma Behringer.

## 5. Licencia

UltranetReceiver tiene `license: null`. Su HDL, su mezclador a estéreo y su bitstream no se copian. El código propio de C02 se escribirá después de cerrar el formato medido. Quartus u otra cadena externa hará la síntesis. Esta entrega no declara compilación.

## 6. Alimentación, consumo y BOM

| Elemento | Estado |
|---|---|
| MKR Vidor 4000 | Referencia. I/O 3,3 V. Placa en fin de vida |
| DE10-Lite | FPGA de banco. Entrada 5 V. GPIO 3,3 V LVTTL. El pin de 5 V del conector no es una entrada de señal |
| Consumo | Pendiente del bitstream. La entrada de la DE10-Lite es 5 V |
| Reloj externo | El de la placa elegida. Frecuencia Ultranet pendiente de C01 |
| FIFO | Puede usar RAM embebida. Profundidad pendiente del presupuesto de latencia de 0,3 ms de FPGA, que es asignación orientativa, no medida |

## 7. Puntos de prueba

- Cada salida de C01, ya a nivel lógico.
- Reloj recuperado.
- Indicador de sincronización.
- Contador de muestras.
- Palabra de error.
- Salida hacia C03, cuando C03 cierre el enlace.

## 8. Criterios de aceptación

| ID | Criterio |
|---|---|
| C02-T1 | 16 canales independientes capturados, sin mezcla |
| C02-T2 | Canales 8 y 9 alineados en el mismo instante |
| C02-T3 | Contador avanza con el reloj de captura |
| C02-T4 | Pérdida de entrada marca inválido y no entrega muestras viejas |
| C02-T5 | Desbordamiento queda contado |
| C02-T6 | Licencia del código propio y de cualquier dependencia documentada |

Ninguna prueba se ha ejecutado.

## 9. Montaje

No montar. C01 sigue sin medida y la DE10-Lite no tiene pines asignados ni síntesis.

## 10. Pendientes

- Medida de C01.
- Síntesis de prueba en la DE10-Lite, después de la medida de C01.
- Profundidad de FIFO y pines de C03.
- Consumo y herramienta de la revisión concreta.
- Código propio. No reutilizar UltranetReceiver.

## 11. Referencias

- Arduino, MKR Vidor 4000: https://docs.arduino.cc/hardware/mkr-vidor-4000
- Arduino, hoja ABX00022: https://docs.arduino.cc/resources/datasheets/ABX00022-datasheet.pdf
- Terasic, DE10-Lite: https://www.terasic.com.tw/cgi-bin/page/archive.pl?CategoryNo=218&Language=English&No=1021
- Manual DE10-Lite, tabla 3-7: https://www.mouser.com/datasheet/3/996/1/DE10_Lite_User_Manual.pdf
- Altera, 10M50DAF484C7G: https://www.altera.com/products/fpga/max-10/series/10m50-f484/10M50DAF484C7G
- Altera, DE10-Lite, estado de producción y P0466: https://www.altera.com/partners/offering/po-2853/max-10-device-family-de10-lite-board
- Plan maestro, sección 3

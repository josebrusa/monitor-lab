# MPL-C03 — Interfaz FPGA-procesador

Contrato: plan maestro MPL v2.0 y prompt MPL-C03. Diseño conceptual. Los pines quedan abiertos porque C02 y C04 no han elegido ambos extremos.

## 1. Alcance

Llevar 16 canales, 48 kHz, desde la FPGA al procesador, con tramas del mismo instante, contador, sincronización y desbordamiento.

Caudal PCM: 2,304 MB/s a 24 bits, o 3,072 MB/s con palabras de 32 bits. Capacidad orientativa: 10 MB/s sostenidos, o un equivalente justificado.

## 2. Comparación

| Enlace | Caudal frente al mínimo | Reloj | DMA y host | Estado |
|---|---|---|---|---|
| TDM | 16 canales caben en un enlace serie si el reloj de bit cubre 3,072 MB/s más cabecera | Maestro por definir | Habitual en SoC de audio. El CM4 expone PCM, usado ya por el DAC de la petaca, no como captura de 16 canales del Core | Candidato |
| SPI con DMA | 3,072 MB/s son 24,576 Mbit/s. Hace falta margen para cabecera y huecos | Maestro por definir | En CM4, SPI maestro tiene DMA documentado en BCM2711. El modo esclavo SPI del BCM2711 no tiene capítulo de periféricos en esa hoja | Candidato de estudio. CM4 no es el procesador cerrado del Core |
| USB Audio multicanal | 16 x 24 bit x 48 kHz = 2,304 MB/s, dentro de USB high-speed | El dispositivo USB | Linux documenta gadget UAC2. El CM4IO ofrece USB 2.0 | Candidato. Latencia y canal de estado aparte pendientes |

No se elige enlace. C04 no ha elegido procesador. El CM4 solo sirve como host de banco posible, igual que en la petaca, y el plan maestro prohíbe cerrar el procesador definitivo antes de validar compatibilidad.

## 3. Contrato de trama

Cada trama contiene:
- 16 muestras del mismo instante, orden de canal documentado;
- contador de muestras de C02;
- estado de sincronización;
- indicador de desbordamiento;
- validez.

El mapa de canales se publica cuando C02 capture los dos grupos. Hasta entonces el orden 1 a 16 es el del plan maestro, pendiente de comprobar en los canales 8 y 9.

Formato de cable, ancho de palabra y CRC quedan pendientes de la elección del enlace.

## 4. Reloj, niveles y conectores

- Maestro de reloj: pendiente.
- Nivel lógico: 3,3 V si ambos extremos lo admiten. C02 compara placas a 3,3 V. El procesador de C04 no está elegido.
- Adaptación de nivel: solo si un extremo no es de 3,3 V.
- Conector: pendiente. No se cierra pinout.

## 5. FIFO y latencia

La asignación orientativa del plan maestro es 0,3 ms para FPGA-host. No es una medida. El búfer debe absorber al menos una trama y registrar desbordamiento. La profundidad se calcula cuando exista el enlace.

## 6. Puntos de prueba

- Reloj del enlace.
- Datos y, si existe, selección de trama.
- Contador y validez en el lado FPGA y en el lado host.
- Línea de desbordamiento o bit equivalente.

## 7. Criterios de aceptación

| ID | Criterio |
|---|---|
| C03-T1 | Caudal sostenido de 16 canales sin pérdida durante la prueba de banco |
| C03-T2 | Cada trama contiene 16 muestras del mismo instante |
| C03-T3 | Contador, validez y desbordamiento llegan al host |
| C03-T4 | Latencia del tramo medida, no estimada |
| C03-T5 | Pines cerrados solo con ambos extremos elegidos |

Ninguna prueba se ha ejecutado.

## 8. Montaje

No montar. Faltan FPGA y procesador.

## 9. Pendientes

- Elegir enlace después de C04.
- Temporización, DMA y conector.
- Medida de latencia y ocupación de búfer.

## 10. Referencias

- Plan maestro, sección 3
- Raspberry Pi, BCM2711 ARM Peripherals, SPI maestro y tabla DMA
- Linux, USB gadget UAC2, documentación de pruebas del kernel
- MPL-C02 y MPL-C04

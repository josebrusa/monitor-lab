# MPL-P01 — Procesador, Ethernet y DAC de laboratorio

Contrato: plan maestro MPL v2.0 y prompt MPL-P01. Este documento es diseño conceptual y verificación documental. No hay simulación Cirkit, ni montaje, ni medición física.

## 1. Alcance

Incluye CM4 de banco, CM4IO oficial, Ethernet Gigabit, DAC PCM5102A, alimentación de la portadora y medición estéreo de línea.

Queda fuera: amplificador, potenciómetro, jack de auriculares, watchdog, mute físico, USB-C de producto, PoE, Wi-Fi de audio y la plataforma de producción. El CM4 no queda aprobado como plataforma definitiva.

Software externo, fuera del esquema: Linux/ALSA, recepción RTP, mezcla 16 a estéreo, ASRC y limitador. En este bloque solo se exige reproducción local de línea para validar el DAC.

## 2. Selección de referencias

| Función | Fabricante | Referencia | Criterio |
|---|---|---|---|
| Módulo de cálculo | Raspberry Pi | CM4002016 | 2 GB RAM, 16 GB eMMC, sin radio. Coincide con el candidato del plan maestro. |
| Portadora de banco | Raspberry Pi | Compute Module 4 IO Board | Portadora oficial. El código de pedido de distribuidor SC0326 debe confirmarse en la etiqueta de la unidad recibida. |
| DAC | Texas Instruments | PCM5102APW | TSSOP-20. Hoja SLAS859C, revisión C, mayo 2015. |
| Portador DAC | Placa propia | Figura 33 de SLAS859C | Decisión D-P01-03. El montaje espera a que esa placa exista y se compruebe. |

No se adopta el módulo PCM5102 de ejemplo del documento RP-009699. Raspberry Pi indica que esas placas no se recomiendan para productos nuevos, el ejemplo alimenta VIN a 5 V y no identifica fabricante ni revisión. GY-PCM5102 y los módulos equivalentes tampoco se adoptan: no tienen fabricante ni revisión, y el esquema comunitario consultado alimenta los reguladores desde 5 V. HiFiBerry confirma que DAC+ usa PCM5122 y declara que no publica esquemas de sus placas. Tampoco se adopta PCM5102EVM-U: es una placa USB con TAS1020B y SRC4392, no un consumidor I2S directo del CM4. PCM5102 y PCM5102A no se tratan como el mismo pedido.

Precio de lista del CM4002016 en el product brief de julio de 2026: 82,50 USD, sin impuestos. No es cotización, ni stock, ni precio en euros.

## 3. Esquema de bloques

```text
Fuente 12 V, punta positiva 2,1 mm
        |
        v
CM4IO J19 ---- 12 V a 5 V interno ---- CM4002016
        |                                 |
        |                                 +---- PHY Ethernet ---- RJ45 CM4IO ---- red de banco
        |                                 |
        |                                 +---- GPIO 3,3 V
        |                                        GPIO18 PCM_CLK  -> BCK
        |                                        GPIO19 PCM_FS   -> LRCK
        |                                        GPIO21 PCM_DOUT -> DIN
        |                                        3,3 V           -> DVDD, AVDD, CPVDD
        |                                        GND             -> DGND, AGND, CPGND, SCK, FMT, FLT, DEMP
        v
PCM5102APW (modo hardware, I2S, PLL desde BCK)
        |
        +---- OUTL / OUTR ---- filtro 470 ohm + 2,2 nF ---- bornes de línea
                                                          carga >= 1 kohm
                                                          instrumento, no auriculares
```

Cirkit Designer no forma parte de esta entrega. CM4, CM4IO y el TSSOP del PCM5102A se tratan como bloques externos documentados. La validación eléctrica queda fuera de cualquier simulador.

## 4. Reloj e interfaz digital

Raspberry Pi no proporciona MCLK en sus placas. El PCM5102A puede trabajar a 3 hilos: si SCK permanece a masa durante 16 periodos de LRCK mientras BCK y LRCK son válidos, el PLL interno genera el reloj de sistema desde BCK. Fuente: SLAS859C, sección 9.3.5.3.

A 48 kHz el PLL admite BCK = 32 fs (1,536 MHz) o 64 fs (3,072 MHz). La configuración ALSA real debe medirse; no se da por hecha.

El CM4 es productor de reloj. El DAC es consumidor. Formato: FMT a masa, I2S. FLT a masa, latencia normal, 20/fs. DEMP a masa, deénfasis apagado. A 48 kHz la deénfasis no aplica.

Datos I2S: con LRCK bajo, canal izquierdo; con LRCK alto, canal derecho. El DAC captura DIN en el flanco de subida de BCK.

## 5. Tabla pin a pin

### 5.1 CM4IO, conector HAT de 40 vías, hacia el DAC

El CM4IO declara un conector HAT estándar de 40 vías. El mapa siguiente es el de la documentación oficial del conector Raspberry Pi de 40 pines, que el CM4IO adopta. Fuente: Raspberry Pi, documentación de hardware, tabla del conector de 40 pines; CM4 datasheet RP-008168 release 4, tabla de funciones alternativas, GPIO18 a GPIO21 en ALT0 PCM; RP-009699, tabla 2.

| Pin físico HAT | Señal | Destino PCM5102A | Nivel |
|---|---|---|---|
| 12 | GPIO18 / PCM_CLK | BCK, pin 13 | 3,3 V |
| 35 | GPIO19 / PCM_FS | LRCK, pin 15 | 3,3 V |
| 40 | GPIO21 / PCM_DOUT | DIN, pin 14 | 3,3 V |
| 38 | GPIO20 / PCM_DIN | Sin conectar | Entrada del CM4, no usada |
| 1 o 17 | 3V3 | DVDD pin 20, AVDD pin 8, CPVDD pin 1, y XSMT pin 17 en este banco | 3,3 V |
| 6, 9, 14, 20, 25, 30, 34 o 39 | GND | DGND pin 19, AGND pin 9, CPGND pin 3, SCK pin 12, FMT pin 16, FLT pin 11, DEMP pin 10 | 0 V |
| 2 o 4 | 5 V | No conectar al DAC | 5 V |

Pines CM4 del mismo bus, por si hay que medir en el conector de alta densidad: GPIO18 pin 49, GPIO19 pin 26, GPIO20 pin 27, GPIO21 pin 25. Fuente: CM4 datasheet, tabla 6.

En este banco XSMT se une a AVDD, opción expresa de SLAS859C cuando no se usa mute por pin. El mute físico pertenece a P03. XSMT no puede quedar flotante.

LDOO, pin 18, solo lleva 0,1 µF a DGND. No se une a 3,3 V.

### 5.2 PCM5102APW, encapsulado PW, vista superior

Fuente: SLAS859C, sección 7 y figura 33.

| Pin | Nombre | Conexión de banco |
|---|---|---|
| 1 | CPVDD | 3,3 V; 10 µF y 0,1 µF a AGND |
| 2 | CAPP | 2,2 µF a CPGND |
| 3 | CPGND | Masa analógica |
| 4 | CAPM | 2,2 µF a VNEG |
| 5 | VNEG | 2,2 µF a AGND |
| 6 | OUTL | 470 ohm en serie; 2,2 nF a AGND tras la resistencia |
| 7 | OUTR | Igual que OUTL |
| 8 | AVDD | 3,3 V; 10 µF y 0,1 µF a AGND |
| 9 | AGND | Masa analógica |
| 10 | DEMP | Masa |
| 11 | FLT | Masa |
| 12 | SCK | Masa, modo PLL de 3 hilos |
| 13 | BCK | GPIO18 |
| 14 | DIN | GPIO21 |
| 15 | LRCK | GPIO19 |
| 16 | FMT | Masa |
| 17 | XSMT | AVDD en P01 |
| 18 | LDOO | 0,1 µF a DGND |
| 19 | DGND | Masa digital |
| 20 | DVDD | 3,3 V; 10 µF y 0,1 µF a DGND |

La figura 33 es un esquema simplificado de aplicación, no una especificación garantizada por TI. Si se usa un módulo comercial, esta tabla vale en los pines del chip. El conector del módulo se reescribe solo después de ver su esquema y la serigrafía de la unidad recibida.

### 5.3 Ethernet

El CM4 integra PHY Gigabit. El CM4IO lleva esos pares a un magjack 1:1. En P01 se usa un latiguillo Ethernet de banco. No se monta HAT PoE. No se usa Wi-Fi. Fuente: CM4IO datasheet, sección 2.4; CM4 datasheet, sección 2.2.

## 6. Tensiones y niveles

| Nudo | Valor documental | Fuente |
|---|---|---|
| Entrada CM4IO J19 | 12 V, punta positiva, 2,1 mm. Sin PCIe ni ventilador admite 7,5 V a 28 V | CM4IO datasheet, sección 2.2 |
| CM4 +5 V | 4,75 V a 5,25 V | CM4 datasheet, pinout de alimentación |
| GPIO CM4IO | 3,3 V por defecto, R5 montada. No mover R5 a R4 | CM4IO datasheet, sección 2.14 |
| GPIO VOH | Mínimo GPIO_VREF − 0,4 V | CM4 datasheet, tabla 4 |
| GPIO VIH / VIL a 3,3 V | VIH mínimo 2,0 V; VIL máximo 0,8 V | CM4 datasheet, tabla 4 |
| PCM5102A AVDD, CPVDD, DVDD | Nominal 3,3 V. DVDD a 3,3 V: 3,1 V a 3,46 V recomendado; AVDD 3,0 V a 3,46 V | SLAS859C, condiciones recomendadas |
| PCM5102A máximo absoluto de alimentación | 3,9 V | SLAS859C, máximos absolutos |
| Entrada digital con DVDD = 3,3 V | VIH 0,7 × DVDD; VIL 0,3 × DVDD | SLAS859C, características eléctricas |
| Salida de línea a escala completa | 2,1 V RMS, centrada en masa | SLAS859C |
| Carga de línea | Mínimo 1 kohm; caracterización TI a 10 kohm con el filtro recomendado | SLAS859C |

Con GPIO_VREF = 3,3 V, VOH mínimo 2,9 V supera VIH = 2,31 V del DAC. Los GPIO del CM4 no son tolerantes a 5 V. No aplicar 5 V a BCK, LRCK, DIN, SCK ni a los pines de control.

Las masas AGND, DGND y CPGND deben unirse. SLAS859C pide que no difieran más de 0,2 V máximo en cualquier combinación.

## 7. Consumo

Cifras documentales, no medidas.

| Elemento | Dato | Fuente |
|---|---|---|
| CM4 en reposo | 400 mA típicos a 5 V | CM4 datasheet, tabla 5 |
| CM4 en operación | 1400 mA típicos a 5 V | CM4 datasheet, tabla 5 |
| Presupuesto CM4IO para el CM4 | 9 W | CM4IO datasheet, sección 2.2 |
| PCM5102A DVDD 3,3 V, 48 kHz, −1 dBFS | 8 mA típicos, 13 mA máximos | SLAS859C, página 9 |
| PCM5102A AVDD/CPVDD, 48 kHz, −1 dBFS | 22 mA típicos, 32 mA máximos | SLAS859C, página 10 |
| PCM5102A, suma máxima a 48 kHz y −1 dBFS | 45 mA desde 3,3 V | Suma de los máximos anteriores |
| Regulador 3,3 V del CM4 hacia periféricos | 600 mA | CM4 datasheet, sección 5.4 |
| Carga total de los 28 GPIO | Menos de 50 mA | CM4 datasheet, sección 2.5 |

El DAC, alimentado desde 3,3 V, queda dentro del presupuesto de 600 mA. La corriente real de la fuente de 12 V queda pendiente de medición. No se fija un modelo de fuente sin su hoja de datos. La fuente debe cumplir la normativa del país de uso.

## 8. BOM de banco

| Ítem | Referencia | Cantidad | Estado |
|---|---|---|---|
| CM4 2 GB, 16 GB eMMC, sin radio | CM4002016 | 1 | Candidato documental |
| CM4IO | Compute Module 4 IO Board | 1 | Candidato documental |
| DAC | PCM5102APW | 1 | Referencia cerrada del chip |
| Portador DAC, placa propia figura 33 | PCM5102APW y pasivos de SLAS859C | 1 | Decidido. Bloquea el montaje hasta construirla y comprobarla |
| Fuente 12 V, punta 2,1 mm positiva | Pendiente de hoja de datos | 1 | Bloquea el montaje |
| Latiguillo Ethernet | Cat5e o superior | 1 | Pendiente de compra |
| Carga de línea >= 1 kohm por canal, preferible 10 kohm | Pendiente | 2 | Pendiente de compra |
| Osciloscopio, multímetro, analizador o interfaz de línea | Pendiente | 1 juego | Pendiente de instrumento |

Los pasivos de la figura 33 forman parte de esa BOM: 10 µF y 0,1 µF en DVDD, AVDD y CPVDD; 0,1 µF en LDOO; 2,2 µF en CAPP-CPGND, CAPM-VNEG y VNEG-AGND; 470 ohm y 2,2 nF en cada salida. Esos valores salen de la figura 33 de SLAS859C.

## 9. Puntos de prueba

| Punto | Qué medir |
|---|---|
| J19 | 12 V y polaridad, sin CM4 si hace falta el procedimiento de la portadora |
| 3V3 del HAT, pin 1 o 17 | 3,3 V con DAC alimentado |
| GND del HAT | Referencia |
| Pin 12 | BCK |
| Pin 35 | LRCK, 48 kHz |
| Pin 40 | DIN |
| Pin 2 | 5 V, solo para comprobar que no llega al DAC |
| OUTL y OUTR, después del filtro | Nivel RMS, continua y forma de onda, con carga |
| RJ45 | Enlace y actividad |

## 10. Montaje

1. Trabajar sin alimentación. Confirmar CM4002016 y la revisión impresa de la CM4IO.
2. Encajar el CM4 en la CM4IO. No montar HAT PoE, ni PCIe, ni el DAC todavía.
3. Dejar R5 en la posición de 3,3 V.
4. Verificar continuidad de la placa de la figura 33 contra SLAS859C. Si no coincide, detenerse.
5. Cablear solo las señales de la sección 5. SCK a masa. No usar 5 V.
6. Unir masas. Cables I2S cortos. Separar salidas analógicas de BCK.
7. Conectar la carga de línea. No conectar auriculares, amplificador ni jack de petaca.
8. Alimentar la CM4IO. Comprobar 3,3 V antes de dar por bueno el arranque del DAC.
9. Configurar software y medir.

Raspberry Pi OS: añadir `dtoverlay=i2s-dac` en `/boot/firmware/config.txt` y reiniciar. El DAC es pasivo; el CM4 genera BCK y LRCK. No usar `i2s-master-dac`. Fuente: README de overlays del firmware Raspberry Pi.

La reproducción de línea puede hacerse con ALSA directo. El motor RTP, la mezcla de 16 canales, el ASRC y el limitador siguen siendo software externo y no se declaran compilados ni ejecutados en esta entrega.

## 11. Pruebas de línea

Ninguna de estas pruebas se ha ejecutado.

| ID | Prueba | Criterio de aceptación |
|---|---|---|
| T1 | Inspección sin tensión | Pinout de la placa de la figura 33 coincide con SLAS859C y con la sección 5 |
| T2 | 3,3 V en DVDD, AVDD y CPVDD | Dentro de 3,1 V a 3,46 V en DVDD y 3,0 V a 3,46 V en AVDD/CPVDD |
| T3 | Ausencia de 5 V en entradas del DAC | Ningún pin de señal ni de alimentación del chip supera 3,9 V |
| T4 | Relojes | LRCK = 48 kHz; BCK = 1,536 MHz o 3,072 MHz; SCK = 0 V |
| T5 | Tono 1 kHz solo izquierda, carga >= 1 kohm | Señal en L; R en silencio o diafonía registrada |
| T6 | Tono 1 kHz solo derecha | Señal en R; L registrado |
| T7 | Escala completa | Nivel RMS registrado. El máximo de hoja es 2,1 V RMS; no es un límite de seguridad para oídos |
| T8 | Continua en reposo y en silencio digital | Valor registrado. SLAS859C da, para PCM5102, error de cero bipolar típico ±1 mV y máximo ±2 mV, en las condiciones de la hoja |
| T9 | Ethernet | Enlace Gigabit o el negociado; ping de banco |
| T10 | THD+N y ruido de línea | Registrar. La hoja da THD+N típico −93 dB a 48 kHz y −1 dBFS para PCM5102A, con carga de 10 kohm y el filtro recomendado. El objetivo de petaca ≤ 0,05 % no se aplica todavía a esta salida de línea sin la cadena P02 |

## 12. Criterio de cierre del bloque

P01 queda cerrado en banco solo cuando T1 a T9 tienen resultado medido, la placa de la figura 33 está construida y comprobada, y la auditoría no deja errores críticos abiertos. P01 no autoriza auriculares, ni la etapa P02, ni la plataforma de producción.

## 13. Pendientes

- Construir y comprobar el circuito de la figura 33, y documentar el pinout del conector real de esa placa.
- Confirmar revisión de CM4 y CM4IO recibidas frente a las hojas usadas aquí.
- Elegir fuente de 12 V con hoja de datos y medir corriente.
- Medir BCK real bajo ALSA.
- Ejecutar las pruebas de línea.
- Implementar y medir el software RTP/mezcla/ASRC/limitador; no forma parte del esquema.
- Mantener fuera de este bloque la atenuación hacia 0,5 V RMS de P02. La salida de línea del PCM5102A es 2,1 V RMS y no debe llegar a un amplificador de auriculares sin esa atenuación.

## 14. Referencias

- Raspberry Pi, CM4 datasheet, RP-008168, release 4, build 30/06/2026: https://pip-assets.raspberrypi.com/categories/634-raspberry-pi-compute-module-4/documents/RP-008168-DS-4-cm4-datasheet.pdf
- Raspberry Pi, CM4 product brief, julio 2026: https://pip-assets.raspberrypi.com/categories/634-raspberry-pi-compute-module-4/documents/RP-008169-DS-8-cm4-product-brief.pdf
- Raspberry Pi, CM4IO datasheet, RP-008172: https://pip-assets.raspberrypi.com/categories/756-raspberry-pi-compute-module-4-io-board/documents/RP-008172-DS-1-cm4io-datasheet.pdf
- Raspberry Pi, documentación del conector de 40 pines: https://www.raspberrypi.com/documentation/computers/raspberry-pi.html
- Raspberry Pi, RP-009699, I2S: https://pip-assets.raspberrypi.com/categories/1259-audio-camera-and-display/documents/RP-009699-WP-1-Using%20the%20I2S%20peripherals%20on%20Raspberry%20Pi%20SBCs.pdf
- Raspberry Pi firmware, overlay `i2s-dac`: https://github.com/raspberrypi/firmware/blob/master/boot/overlays/README
- TI, PCM5102A, SLAS859C: https://www.ti.com/lit/ds/symlink/pcm5102a.pdf
- Esquema comunitario GY-PCM5102, no adoptado: https://macsbug.wordpress.com/wp-content/uploads/2021/02/pcm5102a_dac_schematic.pdf
- HiFiBerry, DAC+ usa PCM5122: https://support.hifiberry.com/forum/c/hifiberry-dac/4531
- HiFiBerry, no publica esquemas: https://www.hifiberry.com/docs/hardware/modifying-hifiberry-boards/

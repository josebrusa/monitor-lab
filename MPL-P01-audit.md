# Auditoría MPL-P01

Revisión independiente del diseño conceptual de MPL-P01. La placa de la figura 33 está decidida y no está construida. No hay montaje ni medición. Una tabla coherente no demuestra seguridad eléctrica.

Hojas usadas: CM4 RP-008168 release 4 (30/06/2026), CM4 product brief julio 2026, CM4IO RP-008172 build 2022-06-07, documentación Raspberry Pi del conector de 40 pines, RP-009699, README de overlays, PCM5102A SLAS859C revisión C.

## Decisión

No puede montarse todavía en banco.

El CM4, la CM4IO y el PCM5102APW tienen pinout oficial suficiente para definir el contrato eléctrico. El portador de banco queda decidido como placa propia de la figura 33. Esa placa no está construida. Hasta comprobarla, el montaje sigue bloqueado.

No se libera fabricación. No se autorizan auriculares.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| A1 | Error crítico | La placa de la figura 33 está decidida y no está construida. Los módulos sin fabricante, incluido GY-PCM5102, no tienen revisión verificable. | SLAS859C figura 33; RP-009699; esquema comunitario GY-PCM5102 | Un módulo copiado puede llevar 5 V o un pinout distinto al chip | Construir el PCM5102APW según SLAS859C figura 33 y comprobar esa placa antes de cablear |
| A2 | Error crítico | SCK no puede tomarse del CM4. Raspberry Pi declara que MCLK no está soportado. | RP-009699, tabla 1 | Si SCK queda flotante o mal cableado, el PLL de 3 hilos puede no arrancar | Unir SCK a DGND y comprobar 16 periodos de LRCK con BCK válido, SLAS859C 9.3.5.3 |
| A3 | Error importante | La salida de línea es 2,1 V RMS. El plan de petaca apunta a 0,5 V RMS en baja impedancia después de atenuar. | SLAS859C; plan maestro, cadena analógica | Conectar esta salida a un amplificador de auriculares saltaría P02 | En P01 solo carga >= 1 kohm e instrumento |
| A4 | Error importante | XSMT bajo silencia el DAC. Un pin flotante deja el mute indefinido. | SLAS859C, sección 9.3.3 | Silencio o arranque no repetible | En P01 unir XSMT a AVDD. P03 sustituirá ese puente |
| A5 | Pendiente de documentación | La hoja CM4IO consultada es la build 2022-06-07. El portal indica una actualización posterior del PDF. | PIP, categoría CM4IO | Una revisión de placa distinta puede cambiar detalles menores | Cotejar la unidad recibida con la hoja y el KiCad de esa revisión |
| A6 | Pendiente de documentación | SC0326 aparece en distribuidores, no en el product brief oficial extraído. | Product brief CM4IO 2020; fichas de distribuidor | Riesgo de pedir otra variante | Confirmar el código en la caja oficial antes de comprar |
| A7 | Pendiente de medición | Corriente de la fuente de 12 V, BCK real, nivel RMS, continua, THD+N y ruido | Plan maestro; SLAS859C | Los criterios de línea siguen sin resultado | Ejecutar T1 a T10 cuando A1 esté cerrado |
| A8 | Pendiente de documentación | Software RTP, mezcla, ASRC y limitador no está implementado ni compilado | Prompt MPL-P01; 02_Firmware | P01 puede validar el DAC con ALSA local; la puerta A del plan maestro sigue abierta | Tratar el motor de audio como entrega de firmware aparte |
| A9 | Verificado documentalmente | GPIO18/19/21 del CM4 son PCM_CLK, PCM_FS y PCM_DOUT en ALT0, y el conector de 40 pines los coloca en 12, 35 y 40 | CM4 datasheet tabla 1; documentación del conector de 40 pines | Base del cableado cuando exista portador | Mantener GPIO20 sin uso |
| A10 | Verificado documentalmente | Con DVDD = 3,3 V, VIH del DAC es 2,31 V y VOH mínimo del CM4 es 2,9 V | SLAS859C; CM4 datasheet tabla 4 | Niveles compatibles a 3,3 V | No pasar GPIO_VREF a 1,8 V |
| A11 | Verificado documentalmente | Consumo máximo documental del DAC a 48 kHz y −1 dBFS: 45 mA a 3,3 V, frente a 600 mA del regulador CM4 | SLAS859C páginas 9 y 10; CM4 datasheet sección 5.4 | La alimentación desde 3V3 del HAT es plausible | Medir 3,3 V con el DAC reproduciendo |
| A12 | Mejora | Separar el retorno analógico del cableado I2S cuando se deje el prototipo con hilos | SLAS859C, sección 12.1 | Menos ruido en la medida de línea | Plano de masa común y trazas cortas en el portador definitivo |
| A13 | Verificado documentalmente | CM4002016 es 2 GB, 16 GB eMMC, sin radio | CM4 product brief, julio 2026 | Cumple el candidato del plan maestro | No sustituir por CM4102016 salvo decisión expresa |

## Qué sí puede hacerse antes de montar

Reunir CM4002016, CM4IO, PCM5102APW, los pasivos de la figura 33, fuente de 12 V documentada y cargas de línea. Documentar el conector de la placa construida. Repetir esta auditoría sobre esa tabla.

## Qué no queda demostrado

No hay resultado de Ethernet, I2S, nivel de línea, ruido ni latencia. No hay declaración de compilación. El CM4 sigue siendo plataforma de banco.

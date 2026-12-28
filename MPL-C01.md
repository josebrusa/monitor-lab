# MPL-C01 — Receptor eléctrico Ultranet

Contrato: plan maestro MPL v2.0 y prompt MPL-C01. Diseño conceptual y verificación documental. No hay montaje ni medición física.

## 1. Alcance

Recibir Ultranet por un RJ45 dedicado y entregar dos señales digitales a la FPGA de C02.

Queda fuera: decodificación FPGA, mezcla, Ethernet de audio, PoE, PHY Ethernet y conexión directa a GPIO.

## 2. Lo confirmado por Behringer

| Hecho | Fuente |
|---|---|
| La X32 Rack tiene un conector P-16 Ultranet | Página X32 Rack y manual de usuario |
| Ese conector envía 16 canales a un sistema P16 | Manual X32 Rack, llamada 29 |
| El conector P-16 de la X32 Rack no suministra alimentación | Especificaciones X32 Rack: "P-16 connector, Ultranet (no power supplied)" |
| AES50 exige Cat-5e blindado y 100 m como máximo. Esa regla es de AES50, no un pinout Ultranet | Manual X32 Rack, apartado 5.9 |
| Un ejemplo de estudio del mismo manual menciona un cable Cat5-e blindado para cajas S16 y mezcladores Ultranet | Manual X32 Rack, notas de estudio |
| P16-I y P16-D usan RJ45 y CAT5 blindado. Cada salida Ultranet lleva 16 pistas | Guía rápida POWERPLAY P16-M/P16-I/P16-D, V8.0 |
| Las salidas del P16-I añaden una señal de alimentación para equipos externos | Misma guía |
| El P16-D alimenta mezcladores P16-M por el bus cuando está conectado a red | Misma guía |
| La longitud recomendada en ese sistema es 75 m | Misma guía |
| La tabla Ultranet del sistema P16 declara conversión A/D de 24 bit a 44,1 o 48 kHz. El plan maestro pide verificar frecuencia y resolución efectivas de Ultranet | Misma guía; plan maestro, sección 2 |

La X32 Rack es la fuente del plan maestro. Otras cajas Ultranet pueden poner continua en el cable. El frontal debe poder medir esa diferencia antes de recibir nada.

## 3. Investigación de UltranetReceiver

Repositorio: https://github.com/xn--nding-jua/UltranetReceiver

La API de GitHub devuelve `license: null`. No hay permiso de reutilización.

El Readme.md afirma:
- recepción de dos flujos de 8 canales, descritos como AES3-EBU a 192 kHz, para obtener 16 canales;
- canales 1-8 en los pines 1 y 2, canales 9-16 en los pines 3 y 6;
- esas dos líneas Tx+ pueden ir directamente a la MKR Vidor 4000, y un receptor diferencial queda como mejora posterior;
- el autor dice haber visto en placas Behringer que el P16-I usa un 74LVC245A para sacar Ultranet. Esa observación no está en la documentación Behringer consultada.

El esquema `Schematic.pdf` del mismo repositorio, revisión del 8.11.2023, dibuja un RJ45 SI-52008-F con:
- pines 1 y 2: Ch1-8 TD+ y TD-;
- pin 3: Ch9-16 TD+;
- pines 4 y 5: +15V;
- pin 6: Ch9-16 TD-;
- pines 7 y 8: GND;
- receptor AM26LV32CD;
- carga de 2,2 kohm entre +15V y GND.

Ese esquema es del autor del repositorio. No es documentación Behringer. El mapa de contactos coincide con otras fuentes comunitarias y queda como línea base de diseño en la sección 5. Los 15 V, la carga de presencia y el uso de ese magnetics siguen sin aprobarse.

La conexión directa de una sola línea Tx+ a un pin de la MKR Vidor, que el Readme menciona, queda prohibida por el plan maestro.

## 4. Esquema de bloques

```text
Fuente Ultranet
  X32 Rack: 16 canales, sin alimentación declarada
  P16-I / P16-D: 16 canales y alimentación de bus declarada
        |
        | CAT5 blindado, RJ45
        v
RJ45 dedicado del Core
  sin PHY Ethernet
  sin PoE
  blindaje y contactos accesibles para medida
        |
        +---- medida de continua, contacto a contacto
        |
        +---- aislamiento de cualquier contacto con continua
        |
        v
Protección ESD y limitación, valores pendientes de la medida
        |
        v
Receptor diferencial, candidato AM26LV32
        |
        +---- flujo A hacia FPGA
        +---- flujo B hacia FPGA
```

Cirkit no forma parte de esta entrega. RJ45, receptor y FPGA se validan fuera del simulador.

## 5. Tabla de contactos

Mapa oficial Behringer: no publicado en las fuentes consultadas.

Línea base de diseño, decisión D-C01-03. El receptor no se conecta hasta la medida de la sección 9:

| Contacto RJ45 | Línea base | Estado |
|---|---|---|
| 1 | Ch1-8 TD+ | Línea base. Confirmar forma de onda |
| 2 | Ch1-8 TD- | Línea base. Confirmar forma de onda |
| 3 | Ch9-16 TD+ | Línea base. Confirmar forma de onda |
| 4 | Alimentación de bus, 15 V en fuentes comunitarias | Medir continua. La X32 Rack declara no alimentar |
| 5 | Alimentación de bus, 15 V en fuentes comunitarias | Medir continua. La X32 Rack declara no alimentar |
| 6 | Ch9-16 TD- | Línea base. Confirmar forma de onda |
| 7 | GND | Línea base. Medir continua |
| 8 | GND | Línea base. Medir continua |
| Blindaje | COM unido a GND por 0 ohm en el esquema comunitario | Pendiente de medida |

Fuentes comunitarias que coinciden en este mapa: respuesta de tuck1s en Reverse Engineering Stack Exchange, foro Blue Room, esquema de UltranetReceiver y tutorial de Chris.Dev.Blog. Una tabla que asigne canales 1-8 a los contactos 3 y 6, o 15 V a los contactos 7 y 8, no se usa.

Salida hacia C02, sobre esta línea base:

| Señal | Destino |
|---|---|
| Flujo de 8 canales, grupo A | Entrada FPGA, pin pendiente de C02 |
| Flujo de 8 canales, grupo B | Entrada FPGA, pin pendiente de C02 |
| Masa | Masa de C02 |
| 3,3 V del receptor | Alimentación de C02 o regulador propio, pendiente |

## 6. Receptor candidato

AM26LV32, hoja TI SLLS202H, agosto 2023. No es selección de compra.

| Parámetro | Valor documental |
|---|---|
| Alimentación recomendada | 3,0 V a 3,6 V |
| Modo común de entrada | -0,3 V a 5,5 V |
| Sensibilidad | ±200 mV |
| Tensión diferencial recomendada | ±5,8 V |
| Tensión de entrada absoluta | -4 V a 8 V |
| Frecuencia de conmutación | hasta 32 MHz |

Si la medida encuentra continua por encima de esos límites, el receptor no se conecta a ese contacto. 15 V, si aparecen, quedan fuera del AM26LV32.

La frecuencia real de Ultranet no está publicada por Behringer en las fuentes consultadas. No se cierra el receptor hasta medirla.

## 7. Tensiones, consumo y BOM

| Elemento | Estado |
|---|---|
| Nivel de señal Ultranet | Pendiente de medida |
| Continua en X32 Rack | Behringer declara que no suministra alimentación. Confirmar con medida |
| Continua en P16-I o P16-D | Behringer declara alimentación de bus. Tensión y corriente pendientes |
| Consumo del frontal | Pendiente. El AM26LV32 declara 27 mW típicos, dato de hoja, no de este montaje |
| RJ45 blindado | Referencia pendiente |
| Protección ESD | Referencia pendiente de niveles medidos |
| AM26LV32 | Candidato |
| Carga de presencia | No se monta. El 2,2 kohm del esquema comunitario no está aprobado |

No hay precios. No hay stock confirmado.

## 8. Puntos de prueba

| Punto | Medida |
|---|---|
| Contactos 1 a 8, sin carga | Continua respecto al blindaje y entre pares |
| Cada par candidato | Forma de onda diferencial, amplitud, polaridad y frecuencia |
| Blindaje | Continuidad hasta la masa del frontal, después de decidir el esquema de tierra |
| Salida del receptor | Nivel lógico hacia la FPGA |
| 3,3 V | Alimentación del receptor |

## 9. Medidas seguras

1. Identificar el modelo exacto de la fuente y su firmware.
2. No conectar el cable Ultranet a la CM4IO, a un switch Ethernet ni a un PC.
3. Usar un RJ45 de medida, sin electrónica detrás.
4. Medir continua en los ocho contactos y en el blindaje, con la fuente encendida.
5. Si aparece continua, anotar contactos y tensión. No alimentar el receptor desde esa continua en esta fase.
6. Medir cada par con sonda diferencial o dos canales y resta, masa de la sonda solo si la medida de continua lo permite.
7. Registrar amplitud, polaridad, frecuencia y si los dos grupos están presentes.
8. Repetir con cable desconectado y reconectado.
9. No conectar auriculares. Este bloque no tiene audio analógico.

## 10. Criterios de aceptación

| ID | Criterio |
|---|---|
| C01-T1 | Fuente identificada |
| C01-T2 | Mapa de continua de los ocho contactos medido |
| C01-T3 | La medida confirma que los pares de datos de la línea base son los contactos 1/2 y 3/6 |
| C01-T4 | Niveles dentro del receptor elegido, o receptor cambiado con hoja nueva |
| C01-T5 | Dos flujos entregados a nivel FPGA, sin PHY Ethernet |
| C01-T6 | Ninguna conexión a GPIO directo ni a Ethernet |

Ninguna prueba se ha ejecutado.

## 11. Montaje

No montar el frontal definitivo. El útil de medida del apartado 9 tampoco se construye en esta entrega. El receptor se añade cuando C01-T2 a C01-T4 tengan resultado y la auditoría lo permita.

## 12. Pendientes

- Confirmar con medida la línea base de contactos sobre la X32 Rack disponible.
- Confirmar si la unidad concreta de X32 Rack no presenta continua.
- Elegir RJ45, ESD y receptor con hojas de la revisión comprada.
- Frecuencia, niveles, terminación e impedancia.
- Alineación de los dos grupos de ocho, que se cierra en C02.
- Licencia de cualquier código externo: no reutilizar UltranetReceiver.

## 13. Referencias

- Behringer, X32 Rack: https://www.behringer.com/en/products/0604-AAA
- Behringer, guía rápida X32 Rack: https://cdn-media.empowertribe.com/679c1154216f496fbf2780a798d250da/QSG_BE_0604-AAA_X32_RACK_WW.pdf
- Behringer, manual X32 Rack, copia consultada con la llamada 29 y las especificaciones P-16
- Behringer, guía POWERPLAY P16-M/P16-I/P16-D V8.0: https://cdn-media.empowertribe.com/612a44d8b4d54f809c70e1f0bbd4d0f3/QSG_BE_0609-AAA_P16-Series_WW.pdf
- UltranetReceiver, sin licencia: https://github.com/xn--nding-jua/UltranetReceiver
- Reverse Engineering Stack Exchange, mapa comunitario: https://reverseengineering.stackexchange.com/questions/10860/how-do-i-work-out-the-ultranet-protocol
- Blue Room, mapa comunitario: https://www.blue-room.org.uk/topic/67483-p16m-ethernet-power-problem/
- Chris.Dev.Blog, receptor Ultranet: https://chrisdevblog.com/2025/11/10/tutorial-ultranet-receiver-with-arduino-mkr-vidor-4000/
- TI, AM26LV32, SLLS202H: https://www.ti.com/lit/ds/symlink/am26lv32.pdf

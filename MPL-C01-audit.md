# Auditoría MPL-C01

Revisión independiente del diseño conceptual de MPL-C01. No hay medida sobre una X32 Rack ni montaje.

## Decisión

No puede montarse el frontal.

Behringer confirma 16 canales, conector P-16 y, en la X32 Rack, ausencia de alimentación en ese conector. No publica pinout, niveles, frecuencia ni terminación. El mapa comunitario coincidente queda como línea base de diseño. No cierra el montaje.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| B1 | Error crítico | El pinout RJ45 no está confirmado por Behringer | Manual y página X32 Rack; guía P16 | Conectar el receptor sin medir puede unir datos y continua a una entrada fuera de rango | Usar la línea base de D-C01-03. Medir los ocho contactos antes de conectar el receptor |
| B2 | Error crítico | P16-I y P16-D declaran alimentación de bus; la X32 Rack declara que no la suministra | Guía P16; especificaciones X32 Rack | Un frontal pensado solo para X32 puede recibir continua de otra fuente | Medir continua siempre. No conectar P16-I ni P16-D en la primera medida |
| B3 | Error crítico | UltranetReceiver no tiene licencia | API GitHub, `license: null` | Reutilizar código o PCB no está autorizado | Usarlo solo como pista. No copiar esquema ni firmware |
| B4 | Error importante | El Readme propone llevar una sola línea Tx+ de cada grupo a un pin de la Vidor, y atribuye al P16-I un 74LVC245A sin fuente Behringer | Readme.md de UltranetReceiver | El plan maestro prohíbe GPIO directo y pide receptor diferencial | Mantener receptor diferencial después de la medida. No usar la observación del 74LVC245A como pinout |
| B5 | Pendiente de medida | Frecuencia, amplitud, polaridad, terminación e impedancia | Prompt MPL-C01 | No se puede cerrar el receptor ni la protección | Ejecutar el procedimiento de medida de MPL-C01 |
| B6 | Pendiente de documentación | AM26LV32 admite modo común hasta 5,5 V y entrada absoluta de -4 V a 8 V | TI SLLS202H | Una continua de bus, si existe, queda fuera de ese rango | Aislar contactos con continua antes del receptor |
| B7 | Verificado documentalmente | La X32 Rack tiene un conector Ultranet de 16 canales sin alimentación | Página y especificaciones X32 Rack | Define la fuente de referencia | Usar esa fuente en la primera medida |
| B8 | Verificado documentalmente | El plan maestro separa Ultranet de Ethernet y PoE | Plan maestro, sección 3 | Evita conectar un protocolo que no es Ethernet a un PHY | RJ45 dedicado |
| B9 | Mejora | Dejar puntos de prueba en los ocho contactos y en las dos salidas del receptor | Prompt de auditoría | Permite repetir la medida sin desmontar | Incluirlos en el útil de banco |

## Qué no queda demostrado

No hay captura de señal, ni confirmación medida de los dos grupos de ocho, ni consumo medido. C02 no puede fijar pines de entrada hasta cerrar B1 y B5.

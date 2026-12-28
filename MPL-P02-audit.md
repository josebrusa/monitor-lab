# Auditoría MPL-P02

## Decisión

No puede montarse. La salida de 2,1 V RMS del DAC supera el rango de entrada del TPA6132A2. Faltan atenuador, potenciómetro y P04. No hay auriculares.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| P2-1 | Error crítico | Entrada recomendada 0 a HPVDD+0,3 V; HPVDD máximo absoluto 1,9 V. El DAC entrega 2,1 V RMS, unos 2,97 V de pico | SLOS597B; SLAS859C | Conexión directa fuera de rango y riesgo de daño | Atenuar antes del potenciómetro y del amplificador |
| P2-2 | Error crítico | La EVM sale a jack de auriculares | SLOU230 | Escuchar ahora saltaría la puerta D | Usar solo cargas artificiales, y solo después de P04 |
| P2-3 | Pendiente de documentación | Impedancia de salida en funcionamiento no está en las tablas consultadas | SLOS597B | El objetivo de 1 ohm no está demostrado | Medir o localizar el dato en la revisión de hoja usada |
| P2-4 | Pendiente de medición | 25 mW y 0,02 % son datos típicos del chip a THD 1 % o 20 mW | SLOS597B | No cierran THD+N 0,05 % de la cadena | Medir con cargas de 16, 32 y 250 ohm |
| P2-5 | Verificado documentalmente | Ganancia por G0/G1 e IN+ a masa para entrada simple | SLOS597B, tabla de ganancia | Permite diseñar la cadena | Elegir ganancia junto con la atenuación |
| P2-6 | Mejora | Punto de prueba en la entrada del amplificador | Prompt de auditoría | Permite comprobar el rango antes de dar señal | Incluirlo en el banco |

## Qué no queda demostrado

No hay nivel, ruido, distorsión ni impedancia medidos.

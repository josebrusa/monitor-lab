# Auditoría MPL-C03

## Decisión

No puede montarse. No hay pines cerrados y faltan los dos extremos.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| C3-1 | Error crítico | Cerrar pines ahora incumpliría el prompt | Prompt MPL-C03 | Un conector supuesto puede cruzar reloj y datos | Dejar la tabla de pines vacía hasta elegir FPGA y procesador |
| C3-2 | Pendiente de documentación | SPI esclavo del CM4 no está descrito como periférico completo en BCM2711 | BCM2711 ARM Peripherals | Un enlace que dependa de ese modo esclavo no está demostrado | No usar CM4 como prueba de que SPI esclavo con DMA cumple 10 MB/s |
| C3-3 | Pendiente de medición | 10 MB/s y 0,3 ms son objetivos | Plan maestro | El margen no está medido | Medir caudal y latencia en el enlace elegido |
| C3-4 | Verificado documentalmente | El PCM mínimo es 2,304 MB/s a 24 bits y 3,072 MB/s a 32 bits | Prompt MPL-C03 | Dimensiona el enlace | Mantener cabecera fuera de ese mínimo |
| C3-5 | Mejora | Llevar validez y desbordamiento en la misma trama que las muestras | Plan maestro | El host puede silenciar sin muestras viejas | Incluir esos campos en el contrato |

## Qué no queda demostrado

No hay enlace, ni DMA, ni latencia medida.

# Auditoría MPL-C04

## Decisión

No puede montarse un Core. El emisor y el receptor de banco existen y pasaron una prueba local. El procesador y la captura Ultranet siguen abiertos.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| C4-1 | Pendiente de documentación | Procesador no elegido | Plan maestro, sección 3 | No hay pinout, consumo ni alimentación | Mantener el bloque en requisitos |
| C4-2 | Pendiente de documentación | Grupo multicast, puerto y payload type no publicados | Plan maestro, sección 5 | Una petaca no puede suscribirse | Publicarlos antes de la puerta A |
| C4-3 | Pendiente de medición | El emisor de banco funciona en loopback. No hay prueba en la red de la petaca ni captura Ultranet | firmware/README.md | La puerta A sigue abierta | Repetir el intercambio por Ethernet real |
| C4-4 | Verificado documentalmente | 24 muestras, 1.152 bytes, 2.000 paquetes/s y timestamp +24 | Plan maestro, secciones 2 y 5 | Contrato cerrado | No cambiar el formato al implementar |
| C4-5 | Mejora | Separar generador y captura detrás del mismo emisor | Prompt MPL-C04 | Permite la puerta A sin Ultranet | Conservar esa interfaz |

## Qué no queda demostrado

No hay captura de red, ni 16 canales emitidos, ni silencio ante entrada inválida.

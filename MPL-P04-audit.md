# Auditoría MPL-P04

## Decisión

No puede montarse. El corte por defecto está definido. Umbral, tiempos y componente de desconexión siguen abiertos.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| P4-1 | Error crítico | No hay umbral de continua ni tiempo de apertura justificados | Prompt MPL-P04 | Un umbral inventado puede dejar pasar continua o cortar graves | Fijarlos después del nivel real de P02 y medir con inyección |
| P4-2 | Pendiente de documentación | No hay relé ni equivalente con hoja | Prompt MPL-P04 | Resistencia, ruido y vida del contacto desconocidos | Elegir referencia después de conocer corriente y nivel |
| P4-3 | Verificado documentalmente | El plan pide desconexión independiente del amplificador y estado abierto al arrancar | Plan maestro, sección 4 | Define el contacto normalmente abierto | Mantener ese estado por defecto |
| P4-4 | Mejora | Inyectar continua en un solo canal cada vez | Prompt MPL-P04 | Comprueba que L y R se vigilan por separado | Incluirlo en el procedimiento de banco |

## Qué no queda demostrado

No hay medida de continua, ni de transitorio, ni de distorsión del contacto.

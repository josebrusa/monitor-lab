# Auditoría MPL-P06

## Decisión

No puede montarse. No hay referencias de panel ni corrientes calculadas.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| P6-1 | Pendiente de documentación | LED, pulsadores y conectores no tienen referencia | Prompt MPL-P06 | No se pueden calcular resistencias ni ESD | Elegir referencias antes del esquema de panel |
| P6-2 | Verificado documentalmente | Mute físico y potenciómetro fuera de GPIO | Plan maestro, sección 4 | El volumen y el mute siguen aunque falle Linux | Mantener esas dos conexiones fuera del software |
| P6-3 | Mejora | Reset protegido, no un pulsador expuesto | Plan maestro | Evita un reset accidental en escenario | Definir la protección mecánica en la caja |

## Qué no queda demostrado

No hay panel, ni antirrebote, ni medida de corriente de LED.

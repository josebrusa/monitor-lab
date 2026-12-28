# Auditoría MPL-P05

## Decisión

No puede montarse la alimentación integrada. No hay controlador USB-C, ni protecciones, ni consumo medido.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| P5-1 | Error crítico | No hay rol, negociación ni protección definidos con referencias | Prompt MPL-P05 | Una entrada USB-C mal resuelta puede realimentar o superar corriente | Elegir controlador y protecciones con hoja antes de cablear |
| P5-2 | Pendiente de documentación | La plataforma de producción no está elegida | Plan maestro | No se pueden fijar raíles | Mantener el banco CM4 con la fuente de P01 |
| P5-3 | Verificado documentalmente | PWR y MÓVIL son puertos separados y sin PoE | Plan maestro, sección 4 | Evita mezclar energía y datos | Conservar esa separación |
| P5-4 | Mejora | Medir que MÓVIL no pone tensión en PWR | Prompt MPL-P05 | Comprueba la ausencia de realimentación | Incluirlo en la prueba de fallos |

## Qué no queda demostrado

No hay negociación USB-C, ni consumo, ni prueba de fallo.

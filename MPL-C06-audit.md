# Auditoría MPL-C06

## Decisión

No puede montarse. Faltan tensiones y consumos de los módulos del Core. La entrada de red no está diseñada.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| C6-1 | Pendiente de documentación | C01 y C04 no publican consumo. C02 publica entrada de 5 V y no el consumo del bitstream. C05 publica un máximo de 12,3 W | Bloques anteriores | No hay fuente común dimensionada | Usar fuentes de banco solo con hoja, cuando cada módulo exista |
| C6-2 | Verificado documentalmente | El plan prohíbe diseñar la red sin revisión especializada | Plan maestro, sección 3 | Un diseño de red ahora quedaría fuera de contrato | Dejar esa entrada fuera de esta entrega |
| C6-3 | Mejora | Mantener fuentes independientes en banco | Prompt MPL-C06 | Permite medir un bloque sin esperar al rack | Separar tierras de medida y anotar cada fuente |

## Qué no queda demostrado

No hay consumo, ni térmica, ni secuencia de arranque.

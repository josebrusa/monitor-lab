# Auditoría MPL-C05

## Decisión

No puede montarse. No hay switch elegido que cumpla a la vez 16 puertos, gestión, IGMP y ausencia de PoE.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| C5-1 | Error importante | GS316 no es gestionable | Hoja NETGEAR GS316 | No hay IGMP snooping | No usarlo para la distribución multicast |
| C5-2 | Error importante | GS316EP y GS316EPP tienen PoE+ | Hoja NETGEAR | El plan excluye PoE en v1 | No adoptarlos mientras esa exclusión siga |
| C5-3 | Pendiente de documentación | Falta un modelo que cumpla los cuatro requisitos | Prompt MPL-C05 | C05 sigue abierto | Buscar ficha con IGMP, querier y sin PoE |
| C5-4 | Verificado documentalmente | El plan asigna puertos 1 a 16 y separa Ultranet | Plan maestro, sección 3 | Fija el reparto | Conservar esa tabla |
| C5-5 | Pendiente de medición | No está comprobado que el audio no llegue al punto de acceso | Plan maestro | El aislamiento sigue abierto | Capturar en el puerto 14 con el switch elegido |

## Qué no queda demostrado

No hay IGMP en un equipo real, ni aislamiento del puerto de acceso.

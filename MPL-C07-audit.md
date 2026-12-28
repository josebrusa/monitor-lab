# Auditoría MPL-C07

## Decisión

El Core no puede montarse ni declararse completo. C01, C02, C03, C04, C05 y C06 tienen pendientes críticos. No se fabrica PCB.

## Hallazgos

| ID | Clase | Hallazgo | Fuente | Impacto | Corrección |
|---|---|---|---|---|---|
| C7-1 | Error crítico | Ultranet tiene línea base comunitaria y no tiene medida sobre la fuente | MPL-C01-audit | El frontal del rack no se puede cablear | Medir antes de integrar |
| C7-2 | Error crítico | El enlace y el procesador no están elegidos. FPGA y switch de banco no están medidos | Auditorías C02 a C05 | No hay interfaces cerradas | No dibujar el rack como si estuvieran cerradas |
| C7-3 | Pendiente de documentación | 2U es una previsión | Plan maestro, sección 3 | Mecánica y térmica abiertas | Medir módulos reales antes del plano |
| C7-4 | Verificado documentalmente | El orden separa Ultranet, doce Ethernet, servicio y punto de acceso | Plan maestro, sección 3 | Evita mezclar audio y control | Conservar esa separación |
| C7-5 | Mejora | Mantener módulos reemplazables | Plan maestro | Un fallo de frontal o FPGA no obliga a cambiar el rack entero | Reservar esa mecánica cuando existan los módulos |

## Qué no queda demostrado

No hay Core, ni doce puestos, ni ensayo de estabilidad.

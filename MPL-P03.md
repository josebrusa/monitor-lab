# MPL-P03 — Watchdog, mute y supervisión

Contrato: plan maestro MPL v2.0 y prompt MPL-P03. Diseño conceptual. El hardware manda sobre el software.

## 1. Alcance

Watchdog externo, supervisor de tensión, mute físico, lógica de habilitación y orden de apagado hacia el amplificador y P04.

Estado por defecto: salida desconectada y amplificador apagado.

## 2. Condiciones de habilitación

La salida solo se habilita si se cumplen todas:
- alimentación estable;
- audio válido;
- watchdog satisfecho;
- mute no activado;
- sin fallo de continua de P04.

Si falta una, EN del TPA6132A2 queda bajo y P04 permanece abierto.

## 3. Candidatos

### Watchdog TPS3430

Hoja TI SBVS366A, octubre 2021. Candidato, no compra cerrada.

- Alimentación 1,6 V a 6,5 V.
- WDI necesita un flanco dentro de la ventana.
- Salida WDO activa a nivel bajo, drenador abierto.
- Con CWD sin conectar, SET0 = 0 y SET1 = 1: límite superior típico 27,5 ms, máximo 31,625 ms; límite inferior máximo 2,22 ms.
- Con CWD a 10 kohm hacia VDD, SET0 = 1 y SET1 = 1: límite superior típico 11,0 ms, máximo 12,65 ms; límite inferior máximo 2,22 ms.

Los dos máximos caben en el objetivo de corte menor de 50 ms. El pulso de WDI tiene que salir del progreso real de audio, dentro de la ventana elegida. Un GPIO que el software deje fijo no cuenta como progreso.

### Supervisor TPS3890

Hoja TI SLVSD65A, mayo 2016. Candidato.

- Precisión de umbral 1 %.
- RESET abierto, activo a nivel bajo.
- Retardo por condensador en CT.
- TPS389033: umbral negativo 3,17 V para un raíl nominal de 3,3 V.

El raíl vigilado de la petaca integrada se cierra en P05. En el banco CM4, el supervisor debe mirar el raíl que alimenta el DAC y la lógica de seguridad, no un valor supuesto.

## 4. Tabla de estados

| Alimentación | Audio válido | Watchdog | Mute | Fallo P04 | EN amplificador | P04 |
|---|---|---|---|---|---|---|
| No estable | X | X | X | X | Bajo | Abierto |
| Estable | No | X | X | X | Bajo | Abierto |
| Estable | Sí | No satisfecho | X | X | Bajo | Abierto |
| Estable | Sí | Satisfecho | Activado | X | Bajo | Abierto |
| Estable | Sí | Satisfecho | No | Sí | Bajo | Abierto |
| Estable | Sí | Satisfecho | No | No | Alto | Cerrado, solo tras el arranque del amplificador |

La secuencia exacta entre EN y el cierre de P04 se mide: el TPA6132A2 declara 5 ms típicos de arranque.

## 5. Mute

El pulsador de mute actúa sobre la lógica de habilitación. El software puede informar del estado. El software no puede anular el mute ni el watchdog.

En P01, XSMT del DAC está unido a AVDD. P03 sustituye ese puente cuando exista la lógica. Hasta entonces P01 no se integra con auriculares, y P01 sigue sin montar.

## 6. Progreso de audio

La señal de progreso debe indicar que hay muestras nuevas. El origen concreto, I2S o un GPIO conmutado por el camino de audio, se cierra con la plataforma. En el CM4 de banco, GPIO y niveles son los de P01: 3,3 V.

Una simulación lógica no demuestra el corte en Linux real. La prueba de cuelgue se hace parando el progreso y midiendo el tiempo hasta EN bajo y P04 abierto.

## 7. Criterios de aceptación

| ID | Criterio |
|---|---|
| P03-T1 | Sin alimentación, salida abierta y amplificador apagado |
| P03-T2 | Mute abre la cadena aunque Linux siga en marcha |
| P03-T3 | Cuelgue o pérdida sostenida corta en menos de 50 ms, medido |
| P03-T4 | Caída de tensión corta por el supervisor, sin esperar al software |
| P03-T5 | La recuperación es con rampa, después de audio válido |

Ninguna prueba se ha ejecutado.

## 8. Montaje

No montar. P02 y P04 no están cerrados, y el mute todavía no sustituye el puente de XSMT.

## 9. Pendientes

- Polarización de SET0, SET1 y CWD de la unidad elegida.
- Raíl vigilado y umbral.
- Lógica que combina las cinco condiciones, con referencias y niveles.
- Consumo de esa lógica.
- Origen del pulso de progreso.

## 10. Referencias

- TI, TPS3430, SBVS366A: https://www.ti.com/lit/ds/symlink/tps3430.pdf
- TI, TPS3890, SLVSD65A: https://www.ti.com/lit/ds/symlink/tps3890.pdf
- Plan maestro, sección 4
- MPL-P02

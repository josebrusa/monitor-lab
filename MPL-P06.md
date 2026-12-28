# MPL-P06 — Indicadores, pulsadores y conectores

Contrato: plan maestro MPL v2.0 y prompt MPL-P06. Diseño conceptual. Sin aplicación gráfica.

## 1. Elementos

| Elemento | Función | Conexión |
|---|---|---|
| LED PWR | Alimentación presente | P05 |
| LED AUDIO | Audio válido | Camino de audio, detalle pendiente |
| LED CONTROL | Enlace de control futuro | Fuera del camino crítico |
| LED CLIP | Recorte | Detector pendiente |
| MUTE | Mute físico | P03, independiente del software |
| VINCULAR | Vinculación futura | Fuera del camino crítico |
| RESET protegido | Reset protegido | Acceso protegido, detalle mecánico pendiente |
| Potenciómetro estéreo | Volumen | Analógico, P02. No va a GPIO |
| Ethernet bloqueable | Red de audio | Plataforma de la petaca |
| Jack TRS | Salida | Después de P04 |
| USB-C PWR | Energía | P05 |
| USB-C MÓVIL | Datos | P05 |

## 2. Cálculo pendiente

Resistencias de LED, corriente por GPIO, antirrebote, polarización y ESD no se calculan hasta conocer:
- tensión del raíl de cada LED;
- corriente admitida por el GPIO de la plataforma;
- modelo de LED y de pulsador;
- conector Ethernet y jack de la revisión comprada.

En el banco CM4, los GPIO son de 3,3 V y no toleran 5 V, según P01. Esa regla vale solo para ese banco.

## 3. Estados eléctricos

| Estado | MUTE | Salida |
|---|---|---|
| Reposo, mute libre | No activado | Sigue sujeta a P03 y P04 |
| Mute pulsado | Activado | P03 apaga y P04 abre |
| Sin alimentación | X | P04 abierto, LED apagados |

La polaridad de cada pulsador se fija con el esquema de P03. Aquí solo queda el requisito: mute físico, sin depender de Linux.

## 4. Criterios de aceptación

| ID | Criterio |
|---|---|
| P06-T1 | Mute corta aunque el software esté detenido |
| P06-T2 | El potenciómetro cambia el nivel sin GPIO |
| P06-T3 | Cada LED tiene resistencia calculada para su raíl |
| P06-T4 | Reset no actúa con una pulsación accidental |
| P06-T5 | Ethernet, jack y USB-C coinciden con las referencias compradas |

Ninguna prueba se ha ejecutado.

## 5. Montaje

No montar. Faltan referencias y la plataforma de producción.

## 6. Pendientes

- Referencias de LED, pulsadores, potenciómetro, jack, Ethernet y USB-C.
- Corrientes y resistencias.
- ESD de conectores.
- Mecánica del reset protegido.

## 7. Referencias

- Plan maestro, sección 4
- MPL-P02, MPL-P03, MPL-P05

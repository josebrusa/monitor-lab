# MPL-P07 — Integración completa MPL Personal

Contrato: plan maestro MPL v2.0 y prompt MPL-P07. Integración documental. No hay petaca montada.

## 1. Cadena

```text
Ethernet
  -> motor de audio: RTP, búfer, mezcla 16 a estéreo, ASRC, limitador
  -> I2S
  -> PCM5102A
  -> atenuación
  -> potenciómetro
  -> TPA6132A2
  -> P04
  -> jack TRS

P05 alimentación
P03 mute, watchdog y supervisor
P06 indicadores y conectores
USB-C MÓVIL solo control futuro
```

## 2. Banco y producto

| Parte | Banco | Producto |
|---|---|---|
| Procesador | CM4002016 y CM4IO | No aprobado |
| DAC | PCM5102APW, placa de la figura 33 sin construir | Pendiente |
| Amplificador | TPA6132A2 candidato | Pendiente de medida |
| Alimentación | 12 V en CM4IO | USB-C PWR, P05 abierto |
| Protección | P03 y P04 conceptuales | Obligatoria antes de auriculares |

## 3. Interfaces

| Desde | Hacia | Estado |
|---|---|---|
| P01 I2S | DAC | Contrato eléctrico escrito. Montaje bloqueado |
| P01 línea | P02 | 2,1 V RMS. Atenuación obligatoria |
| P02 | P04 | Amplificador y umbral abiertos |
| P03 | EN y P04 | Lógica abierta |
| P05 | P03 | Raíles de producción abiertos |
| P06 | P03 y P05 | Referencias abiertas |

La protección física tiene prioridad sobre Linux. El limitador va después del ASRC. El volumen analógico no depende del software.

## 4. BOM consolidada

La suma solo puede usar referencias cerradas. Hoy están cerrados como candidatos documentales el CM4002016, la CM4IO y el PCM5102APW. El resto sigue pendiente. No hay coste total de petaca.

El presupuesto del paquete da una reserva de primera petaca de 217 a 455 €. Es planificación, no cotización, y no incluye el Core.

## 5. Dimensiones y montaje

Caja, sujeción y jack con retención están en el plan maestro como producto final. No hay plano. No se monta.

## 6. Validación

Puerta D: cargas artificiales, fallos inyectados, latencia, ruido, distorsión, consumo y temperatura. Calibración acústica por modelo antes de oídos.

Esta integración no declara la petaca segura para auriculares. No libera fabricación.

## 7. Pendientes críticos

- Montaje de P01.
- Medidas de P02, P03 y P04.
- Alimentación P05 y panel P06.
- Firmware: faltan ASRC, ALSA y la prueba por Ethernet real.
- Segunda petaca e independencia, paso 15 del orden de construcción.

## 8. Referencias

- MPL-P01 a MPL-P06 y sus auditorías
- Plan maestro, secciones 4 y 7
- 03_Presupuesto_y_referencias

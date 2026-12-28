# MPL-P02 — Amplificador y volumen analógico

Contrato: plan maestro MPL v2.0 y prompt MPL-P02. Diseño conceptual. No hay montaje ni auriculares.

## 1. Alcance

Cadena DAC → atenuación fija → potenciómetro logarítmico estéreo → TPA6132A2 o su EVM → protección P04.

P01 deja la salida del PCM5102A en 2,1 V RMS, centrada en masa, con carga mínima de 1 kohm. Esa salida no entra directa al amplificador.

## 2. TPA6132A2

Hoja TI SLOS597B, julio 2017. Candidato, no compra cerrada.

| Parámetro | Valor documental |
|---|---|
| Alimentación | 2,3 V a 5,5 V |
| HPVDD | Generado dentro del chip. Máximo absoluto 1,9 V. No conectar a VDD |
| Entrada recomendada | 0 V a HPVDD + 0,3 V |
| Entrada absoluta | HPVSS − 0,3 V a HPVDD + 0,3 V |
| Ganancia | −6 dB, 0 dB, 3 dB o 6 dB, pines G0 y G1 |
| Entrada | Diferencial. Para señal simple, IN+ a masa |
| Potencia | 25 mW típicos en 16 ohm, THD 1 %, 1 kHz |
| Tensión de salida | 1,1 V RMS típicos en 100 ohm, THD 1 %, VDD 3,6 V |
| Ruido de salida | 5,5 µV RMS ponderado A, dato típico del chip |
| THD+N | 0,02 % típico a 20 mW y 1 kHz |
| Corriente | 2,1 mA típicos sin carga a 3,6 V |
| Apagado | EN bajo. Impedancia de salida en apagado 20 ohm típicos |
| Arranque | 5 ms típicos desde apagado |

La EVM SLOU230 alimenta VDD entre 2,5 V y 5,5 V, entra por RCA y sale por jack de auriculares. Su aviso pide respetar el rango de entrada HPVSS − 0,3 V a HPVDD + 0,3 V. El jack de la EVM no se usa con auriculares en este proyecto.

## 3. Por qué hace falta atenuar

Una senoide de 2,1 V RMS tiene pico de 2,1 × √2 = 2,97 V.

Aunque HPVDD estuviera en su máximo absoluto de 1,9 V, la entrada absoluta llegaría a 2,2 V. 2,97 V supera ese límite. La salida de línea de P01 no puede conectarse a IN− del TPA6132A2.

HPVDD real es interno y menor o igual que ese máximo. El margen se mide en la unidad, después de atenuar.

## 4. Cadena

```text
PCM5102A OUTL/OUTR, 2,1 V RMS
        |
        v
Atenuación fija, valores pendientes
        |
        v
Potenciómetro logarítmico estéreo, valor pendiente
        |
        v
TPA6132A2, ganancia por elegir
        |
        v
P04, desconexión
        |
        v
Carga artificial. Sin auriculares
```

Objetivos del plan maestro, todavía sin medida:
- 0,5 V RMS en 16 ohm y 32 ohm;
- hasta 1 V RMS en 250 ohm, por validar;
- impedancia de salida ≤ 1 ohm;
- ruido ≤ 10 µV RMS ponderado A;
- THD+N ≤ 0,05 % a 1 kHz nominal.

0,5 V RMS en 16 ohm son 15,6 mW. El chip declara 25 mW a THD 1 %. Ese dato no demuestra THD+N de 0,05 %.

La impedancia de salida en funcionamiento no aparece en las tablas consultadas de SLOS597B. El objetivo de 1 ohm queda pendiente de hoja o de medida.

## 5. Ganancia y potenciómetro

La ganancia del chip y la relación de atenuación se calculan juntas, con tolerancia, carga del potenciómetro y volumen máximo. No se fijan resistencias en este documento.

El potenciómetro es analógico y no pasa por GPIO. Su valor queda pendiente porque cambia la carga del DAC y del divisor.

Entrada simple: INL+ e INR+ a masa, según la hoja. Acoplo de entrada: la EVM usa 1 µF. El valor definitivo se cierra con la impedancia elegida.

## 6. Alimentación

VDD del amplificador queda pendiente de P05. El chip admite 2,3 V a 5,5 V. No se toma 5 V del HAT del CM4 sin comprobar el presupuesto de P01 y P05.

EN lo gobierna P03. En reposo y sin habilitación, EN permanece bajo.

## 7. Puntos de prueba

- Salida del DAC.
- Salida del atenuador.
- Cursor del potenciómetro.
- Entrada del amplificador, dentro del rango de la hoja.
- Salida del amplificador, antes de P04.
- VDD, HPVDD y EN.

## 8. Criterios de aceptación

| ID | Criterio |
|---|---|
| P02-T1 | Entrada del amplificador dentro del rango de SLOS597B, a escala completa y volumen máximo |
| P02-T2 | 0,5 V RMS en 16 ohm y en 32 ohm, ambos canales, con carga artificial |
| P02-T3 | 1 V RMS en 250 ohm, o registro de que no es viable |
| P02-T4 | THD+N, ruido e impedancia de salida medidos |
| P02-T5 | Ningún auricular conectado |

Ninguna prueba se ha ejecutado.

## 9. Montaje

No montar. La placa DAC de P01 no está construida. Faltan el valor del atenuador y la protección P04. La EVM no se conecta a la salida de línea de P01.

## 10. Pendientes

- Relación de atenuación y valor del potenciómetro.
- Ganancia G0/G1.
- Tensión VDD.
- Impedancia de salida en funcionamiento.
- Medidas de ruido y distorsión de la cadena completa.

## 11. Referencias

- TI, TPA6132A2, SLOS597B: https://www.ti.com/lit/ds/symlink/tpa6132a2.pdf
- TI, TPA6132A2 EVM, SLOU230: https://www.ti.com/lit/ug/slou230/slou230.pdf
- TI, PCM5102A, SLAS859C
- Plan maestro, sección 4
- MPL-P01

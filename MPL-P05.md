# MPL-P05 — Alimentación y USB-C

Contrato: plan maestro MPL v2.0 y prompt MPL-P05. Diseño conceptual. La portadora CM4 de banco conserva la fuente de 12 V documentada en P01.

## 1. Alcance

Alimentación de la petaca integrada:
- USB-C PWR, solo energía;
- USB-C MÓVIL, solo datos, sin audio y sin realimentación.

Queda fuera: PoE, y cambiar la fuente de 12 V del banco CM4IO.

## 2. USB-C PWR

Requisitos:
- rol de sumidero;
- protección de sobretensión, sobrecorriente e inversión;
- supervisión hacia P03;
- filtrado y regulación separados para analógico y digital.

No se asume corriente sin negociación. Un USB-C sin negociación no autoriza a tomar más corriente que la del rol por defecto, y ese límite debe salir de la especificación USB-C de la revisión usada. Esa cifra no se fija aquí.

La tensión de entrada negociada y los reguladores quedan pendientes. No se inventan raíles de la plataforma de producción, que sigue abierta.

## 3. USB-C MÓVIL

Solo datos y control futuro. ESD en las líneas de datos. Gestión de VBUS y de rol. Sin realimentación hacia PWR. Sin audio.

La compatibilidad con teléfonos queda pendiente. El plan maestro no la da por hecha.

## 4. Banco CM4

La CM4IO sigue con J19, 12 V, punta positiva de 2,1 mm, como en P01. P05 no sustituye esa fuente. El DAC sigue alimentado a 3,3 V desde el HAT, según P01.

## 5. Consumo

| Elemento | Estado |
|---|---|
| CM4 y CM4IO | Cifras documentales en P01. Corriente de 12 V pendiente de medida |
| PCM5102A | Máximo documental 45 mA a 3,3 V, P01 |
| TPA6132A2 | 2,1 mA típicos sin carga. Corriente con carga pendiente |
| Lógica P03 y P04 | Pendiente |
| USB-C PWR | Pendiente de negociación y de reguladores |

No hay presupuesto cerrado de la petaca integrada.

## 6. Criterios de aceptación

| ID | Criterio |
|---|---|
| P05-T1 | PWR no alimenta si el rol o la protección fallan |
| P05-T2 | MÓVIL no inyecta VBUS en PWR |
| P05-T3 | Una sobretensión o un cortocircuito dejan la salida de audio en estado seguro |
| P05-T4 | Consumo medido en los raíles reales |
| P05-T5 | El banco CM4 sigue con su fuente de 12 V |

Ninguna prueba se ha ejecutado.

## 7. Montaje

No montar la alimentación integrada. El banco CM4 tampoco se monta mientras P01 siga bloqueado.

## 8. Pendientes

- Controlador de rol USB-C y protecciones, con hojas.
- Corriente negociada.
- Reguladores y separación analógica.
- Compatibilidad del puerto MÓVIL.
- Unión de masas y chasis.

## 9. Referencias

- Plan maestro, secciones 2 y 4
- MPL-P01, alimentación CM4IO
- Prompt MPL-P05

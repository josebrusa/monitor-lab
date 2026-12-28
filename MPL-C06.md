# MPL-C06 — Alimentación y control físico del Core

Contrato: plan maestro MPL v2.0 y prompt MPL-C06. Diseño conceptual. No se diseña la entrada de red.

## 1. Alcance

Entrada común del producto final, fuentes comerciales, distribución de baja tensión, supervisores, interruptor, indicadores, tierra y chasis.

En banco se admiten fuentes independientes, porque varios módulos siguen sin tensión publicada.

## 2. Consumos

| Bloque | Tensión | Consumo |
|---|---|---|
| Frontal C01 | Pendiente | Pendiente |
| FPGA C02 | 5 V de entrada publicada en DE10-Lite | Consumo del bitstream pendiente |
| Procesador C04 | Pendiente | Pendiente |
| Switch C05 | 100-240 V AC en SG2218 | Máximo publicado 12,3 W. Medida pendiente |
| Punto de acceso | Pendiente | Pendiente |
| Banco CM4, solo si se usa como generador | 12 V en CM4IO, P01 | Corriente de 12 V pendiente de medida |

No se suman máximos inventados. El margen, el arranque y la térmica se calculan cuando cada bloque tenga hoja.

## 3. Indicadores

PWR, ULTRANET, AUDIO, DISTRIBUTION y CONTROL. Su lógica depende de señales que C01, C04 y C05 todavía no entregan. Resistencias pendientes.

## 4. Tierra y chasis

Masa de señal, tierra de protección y chasis se separan en el esquema de producto. El detalle de la entrada de red queda para revisión especializada. Esta entrega no diseña esa entrada.

## 5. Criterios de aceptación

| ID | Criterio |
|---|---|
| C06-T1 | Cada módulo recibe solo la tensión de su hoja |
| C06-T2 | Consumo máximo y de arranque medidos |
| C06-T3 | Un fallo de un raíl no alimenta Ultranet desde Ethernet |
| C06-T4 | Los indicadores siguen el estado real |
| C06-T5 | La entrada de red tiene revisión especializada antes de cablearse |

Ninguna prueba se ha ejecutado.

## 6. Montaje

No montar. En banco, cada fuente independiente necesita su propia hoja antes de conectarse.

## 7. Pendientes

- Tensiones de C01 a C05.
- Fuentes comerciales con aprobación y hoja.
- Protecciones de baja tensión.
- Térmica del rack.
- Revisión de la entrada de red.

## 8. Referencias

- Plan maestro, sección 3
- Prompt MPL-C06
- MPL-C01 a MPL-C05
- Manual DE10-Lite, entrada de 5 V: https://mil.ufl.edu/3701/docs/DE10/DE10-Lite_User_Manual.pdf
- TP-Link, SG2218, consumo máximo: https://static.tp-link.com/upload/product-overview/2026/202601/20260113/SG2218(UN)1.30_datasheet.pdf

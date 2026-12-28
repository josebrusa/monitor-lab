# MPL-C05 — Switch y distribución de red

Contrato: plan maestro MPL v2.0 y prompt MPL-C05. Diseño conceptual. Switch comercial, sin PoE y sin switch propio.

## 1. Plan de puertos

| Puerto | Uso |
|---|---|
| 1 a 12 | Petacas |
| 13 | Emisor del Core |
| 14 | Punto de acceso |
| 15 | Servicio y diagnóstico |
| 16 | Reserva |

Ultranet no entra en este switch.

## 2. Requisitos

- Gigabit.
- 16 puertos.
- Gestionable.
- IGMP snooping.
- Querier propio o externo.
- Comprobar que el audio multicast no sale por el puerto del punto de acceso.
- Sin PoE en v1.
- etherCON o conector bloqueable en el producto, referencia pendiente.
- Latiguillos, alimentación y dimensiones pendientes de la unidad elegida.

## 3. Lo que no se adopta

Un switch no gestionable de 16 puertos no cumple IGMP. El GS316 de NETGEAR, en la hoja consultada, es no gestionable.

GS316EP y GS316EPP declaran IGMP snooping y bloqueo de multicast desconocido. También declaran puertos PoE+. El plan maestro excluye PoE en v1. No se eligen.

TP-Link SG2218 cumple en ficha 16 puertos RJ45, gestión, IGMP snooping y querier, sin PoE declarado. Queda como candidato de banco, decisión D-C05-05. Los dos puertos SFP no forman parte del reparto de petacas.

El presupuesto reserva 100 a 180 € para el switch. Es planificación, no modelo ni stock.

## 4. Punto de acceso

Wi-Fi es control futuro, no audio. Si lleva antenas externas, quedan fuera del camino de audio. Modelo, alimentación y consumo pendientes.

## 5. Criterios de aceptación

| ID | Criterio |
|---|---|
| C05-T1 | Las 12 petacas reciben el multicast suscrito |
| C05-T2 | El puerto del punto de acceso no recibe audio multicast |
| C05-T3 | El puerto de servicio puede capturar diagnóstico |
| C05-T4 | Ningún puerto entrega PoE |
| C05-T5 | Ultranet permanece en otro conector |

Ninguna prueba se ha ejecutado.

## 6. Montaje

No montar. El candidato de banco no está recibido ni medido. El banco de una petaca puede usar un enlace Ethernet directo, como en P01, antes de este switch.

## 7. Pendientes

- Comprobar en la unidad SG2218 recibida IGMP, querier y ausencia de PoE.
- Confirmar consumo, fuente y dimensiones de esa unidad.
- etherCON y latiguillos.
- Punto de acceso.
- Medida de aislamiento del multicast.

## 8. Referencias

- Plan maestro, sección 3
- NETGEAR, GS316: https://www.netgear.com/images/datasheet/switches/gs316_gs324_gs348.pdf
- NETGEAR, GS316EP/GS316EPP: https://www.netgear.com/images/datasheet/switches/GS305EP_GS305EPP_GS308EP_GS308EPP_GS316E_GS316EPP_DS.pdf
- NETGEAR, manual GS316EP, IGMP desactivado por defecto: https://www.downloads.netgear.com/files/GDC/GS316EP/GS316EP_GS316EPP_UM_EN.pdf
- TP-Link, SG2218, ficha 2026: https://static.tp-link.com/upload/product-overview/2026/202601/20260113/SG2218(UN)1.30_datasheet.pdf
- 03_Presupuesto_y_referencias

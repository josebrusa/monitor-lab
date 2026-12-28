# MPL-C07 — Integración completa Core 12

Contrato: plan maestro MPL v2.0 y prompt MPL-C07. Integración documental. El Core no está completo.

## 1. Cadena

```text
Ultranet RJ45
  -> C01 frontal diferencial
  -> C02 FPGA, 16 muestras
  -> C03 enlace
  -> C04 procesador y RTP
  -> C05 switch
  -> 12 Ethernet de petaca

C06 alimentación e indicadores
Punto de acceso solo control futuro
Ethernet de servicio
```

## 2. Rack

El plan prevé rack de 19 pulgadas y 2U. Dimensiones, térmica y módulos reemplazables siguen pendientes. No hay plano.

Trasera prevista: Ultranet dedicado, 12 Ethernet bloqueables, Ethernet de servicio, alimentación común y antenas si procede. Frontal previsto: PWR, ULTRANET, AUDIO, DISTRIBUTION, CONTROL, interruptor y servicio protegido.

## 3. Estado de interfaces

| Interfaz | Estado |
|---|---|
| Ultranet | C01 abierto. Línea base comunitaria adoptada. Medida pendiente |
| FPGA | C02 con DE10-Lite de banco. Producción abierta |
| FPGA-host | C03 sin pines |
| RTP | C04 con contrato, sin emisor implementado |
| Switch | C05 con SG2218 de banco. Unidad sin comprobar |
| Alimentación | C06 sin consumos |

## 4. BOM

No hay BOM consolidada de compra. El frontal y el procesador siguen pendientes. DE10-Lite y SG2218 son candidatos de banco, no compras cerradas. El presupuesto no cierra el coste del Core antes de resolver Ultranet.

## 5. Validación

Puerta B: 16 canales Ultranet alineados, contadores y reconexión.
Puerta C: ruta real sin Mac.
Puerta E: doce puestos, multicast fuera del punto de acceso, ensayos de 1, 4, 24 y 72 horas.

Ninguna puerta está ejecutada.

## 6. Montaje y fabricación

No montar el Core. No fabricar PCB. El prompt impide declarar el Core completo mientras haya bloques críticos conceptuales. Ultranet y el transporte siguen abiertos.

## 7. Pendientes críticos

- Medida de Ultranet.
- Síntesis y pines de la DE10-Lite.
- Enlace y procesador.
- Comprobar SG2218 y el aislamiento del puerto 14.
- Alimentación y térmica.
- Doce puestos y estabilidad.

## 8. Referencias

- MPL-C01 a MPL-C06 y sus auditorías
- Plan maestro, secciones 3 y 7
- 04_Orden_construccion

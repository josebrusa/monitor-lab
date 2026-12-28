# Decisiones MPL-C01

Fecha: 2026-12-28.

## D-C01-01. Fuente de referencia

La fuente prevista del plan maestro es la X32 Rack. Su conector P-16/Ultranet entrega 16 canales y, según Behringer, no suministra alimentación.

## D-C01-02. Otras fuentes Ultranet

P16-I y P16-D sí declaran alimentación por el mismo cable CAT5. El frontal no se conecta a esas fuentes hasta medir tensión continua en los ocho contactos.

## D-C01-03. Pinout

Behringer no publica el pinout RJ45 en las páginas y manuales consultados. El mapa de pines del repositorio UltranetReceiver y de fuentes comunitarias queda como hipótesis de medida, no como conexión aprobada.

## D-C01-04. Separación de Ethernet

Ultranet entra por un RJ45 dedicado. No se conecta al Ethernet de la CM4IO, ni a un PHY Ethernet, ni a PoE, ni directamente a un GPIO.

## D-C01-05. Licencia

El repositorio UltranetReceiver no declara licencia. Su código, esquema y PCB no se reutilizan. Solo sirven como pista de investigación.

## D-C01-06. Receptor

La recepción será diferencial, después del RJ45 y de la protección. AM26LV32 es candidato de estudio, no compra aprobada. Su rango de modo común documentado llega a 5,5 V; no se le aplica ninguna tensión de bus hasta medirla.

## D-C01-07. Montaje

C01 no se monta hasta cerrar, con medida sobre la fuente real, pinout, pares, niveles, polaridad, frecuencia y presencia de continua. El útil de medida tampoco se construye en esta entrega.

## D-C01-08. Cable de la primera medida

La primera medida usa la X32 Rack. El cable de esa medida queda pendiente de la especificación Ultranet de esa consola. Los 75 m y el CAT5 blindado publicados corresponden al sistema P16-I/P16-D.

# Monitor Personal Lab

Documentación de ingeniería del paquete MPL v2.0.

## Bloques

- [MPL-P01.md](MPL-P01.md): CM4, Ethernet y DAC de laboratorio.
- [MPL-P01-audit.md](MPL-P01-audit.md): auditoría de P01.
- [MPL-C01.md](MPL-C01.md): frontal eléctrico Ultranet.
- [MPL-C01-audit.md](MPL-C01-audit.md): auditoría de C01.
- [MPL-C02.md](MPL-C02.md): FPGA candidata.
- [MPL-C02-audit.md](MPL-C02-audit.md): auditoría de C02.
- [MPL-C03.md](MPL-C03.md): enlace FPGA-host.
- [MPL-C03-audit.md](MPL-C03-audit.md): auditoría de C03.
- [MPL-C04.md](MPL-C04.md): procesador y generador RTP.
- [MPL-C04-audit.md](MPL-C04-audit.md): auditoría de C04.
- [MPL-P02.md](MPL-P02.md): amplificador y volumen.
- [MPL-P02-audit.md](MPL-P02-audit.md): auditoría de P02.
- [MPL-P03.md](MPL-P03.md): watchdog y mute.
- [MPL-P03-audit.md](MPL-P03-audit.md): auditoría de P03.
- [MPL-P04.md](MPL-P04.md): detector de continua.
- [MPL-P04-audit.md](MPL-P04-audit.md): auditoría de P04.
- [MPL-P05.md](MPL-P05.md): alimentación y USB-C.
- [MPL-P05-audit.md](MPL-P05-audit.md): auditoría de P05.
- [MPL-P06.md](MPL-P06.md): controles físicos.
- [MPL-P06-audit.md](MPL-P06-audit.md): auditoría de P06.
- [MPL-P07.md](MPL-P07.md): integración de la petaca.
- [MPL-P07-audit.md](MPL-P07-audit.md): auditoría de P07.
- [MPL-C05.md](MPL-C05.md): switch y distribución.
- [MPL-C05-audit.md](MPL-C05-audit.md): auditoría de C05.
- [MPL-C06.md](MPL-C06.md): alimentación del Core.
- [MPL-C06-audit.md](MPL-C06-audit.md): auditoría de C06.
- [MPL-C07.md](MPL-C07.md): integración del Core.
- [MPL-C07-audit.md](MPL-C07-audit.md): auditoría de C07.

## Decisiones

Las decisiones de cada bloque están en [decisions](decisions/README.md).

## Estado

Los bloques P01 a P07 y C01 a C07 están documentados y auditados. Ninguno puede montarse. Las puertas de validación del orden de construcción no se han ejecutado.

El firmware de banco está en [firmware](firmware/README.md): generador, RTP, receptor, búfer, mezcla y limitador. Faltan FPGA, ASRC, ALSA y la prueba por Ethernet real.

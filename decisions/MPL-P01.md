# Decisiones MPL-P01

Fecha: 2026-12-28.

## D-P01-01. Seguir la documentación

Se desarrolla la arquitectura del paquete MPL v2.0. La petaca de banco usa CM4, CM4IO, Ethernet y PCM5102A. No se sustituye por ESP32 ni por Pico.

## D-P01-02. Módulo de banco

El candidato es CM4002016: 2 GB RAM, 16 GB eMMC, sin radio. El CM4 no queda aprobado como plataforma de producción.

## D-P01-03. DAC

La referencia del chip es PCM5102APW. El portador de banco es una placa propia según la figura 33 de SLAS859C. No se adopta GY-PCM5102 ni otro módulo sin fabricante y revisión: los esquemas comunitarios alimentan reguladores desde 5 V y no identifican la unidad. HiFiBerry confirma que DAC+ usa PCM5122 y declara que no publica esquemas de sus placas. No se copia el pinout del módulo de ejemplo de Raspberry Pi ni se usa PCM5102EVM-U como DAC I2S del CM4.

## D-P01-04. Reloj I2S

El CM4 genera BCK y LRCK. SCK del PCM5102A va a masa para el PLL de 3 hilos, porque Raspberry Pi no entrega MCLK.

## D-P01-05. Alimentación del DAC

DVDD, AVDD y CPVDD se alimentan a 3,3 V. No se usa 5 V en el DAC.

## D-P01-06. Mute en este banco

En P01, XSMT se une a AVDD. El mute físico queda para P03.

## D-P01-07. Montaje

P01 no se monta hasta construir y comprobar el circuito de la figura 33, con SCK a masa, alimentación a 3,3 V y salida solo a carga de línea. No hay auriculares en este bloque.

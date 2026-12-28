# MPL-C04 — Procesador central y Ethernet

Contrato: plan maestro MPL v2.0 y prompt MPL-C04. Diseño conceptual. El procesador de producción no se elige en este bloque.

## 1. Alcance

Captura desde C03 o generador interno de 16 señales, emisión RTP L24 multicast, detección de entrada inválida y Ethernet.

Queda fuera: mezcla personal, aplicaciones gráficas, configuración de la X32 y el procesador definitivo.

El plan maestro permite un equipo Linux de banco como generador mientras se investiga Ultranet.

## 2. Contrato de emisión

| Parámetro | Valor |
|---|---|
| Transporte | RTP L24 sobre UDP multicast |
| Normas | RFC 3190 y RFC 3550 |
| Frecuencia | 48 kHz |
| Resolución | 24 bit |
| Canales | 16 mono, intercalados, orden de bytes de red |
| Muestras por canal y paquete | 24 |
| Carga PCM | 1.152 bytes |
| Paquetes por segundo | 2.000 |
| Timestamp | Avanza 24 por paquete, derivado del reloj de captura |
| Cabecera IPv4+UDP+RTP | 40 bytes |
| Paquete IP | 1.192 bytes |
| Grupo, puerto, payload type y SDP | Pendientes de publicación |

Fuente intercambiable:
- generador interno de 16 señales identificables y de nivel controlado;
- captura Ultranet cuando C02 y C03 entreguen tramas válidas.

Si la captura es inválida, el Core deja de emitir audio válido.

## 3. Esquema de bloques

```text
Generador de banco          Captura C03
        \                      /
         \                    /
          v                  v
        selector de fuente
                 |
                 v
        empaquetado RTP L24
                 |
                 v
        Ethernet Gigabit ---- switch de C05
```

Memoria, almacenamiento, reset, watchdog y programación dependen del módulo que se elija después. No se inventan sus tensiones.

## 4. Procesador

No hay módulo cerrado. Requisitos documentados:
- interfaz compatible con el enlace que cierre C03;
- DMA o equivalente para 3,072 MB/s de palabras de 32 bits;
- Ethernet Gigabit;
- Linux o un sistema que permita el emisor RTP;
- separación entre audio y diagnóstico.

Un PC Linux de banco puede generar y emitir mientras Ultranet sigue abierto. Ese PC es herramienta de desarrollo. El plan maestro excluye un ordenador externo del camino de audio del producto.

## 5. Software

El software queda fuera del esquema eléctrico. Módulos previstos en `02_Firmware`:
- mpl-test-generator
- mpl-sender
- mpl-fpga-interface
- mpl-core-monitor

El código de banco está en `firmware/`. Compila y las pruebas unitarias pasan. El intercambio multicast local recibió 20 paquetes sin pérdidas. No hay captura Ultranet ni salida ALSA.

## 6. Criterios de aceptación

| ID | Criterio |
|---|---|
| C04-T1 | 2.000 paquetes por segundo, 1.152 bytes de carga |
| C04-T2 | Timestamp avanza 24 por paquete |
| C04-T3 | 16 canales identificables en un receptor |
| C04-T4 | Entrada inválida detiene el audio válido |
| C04-T5 | Generador y captura usan el mismo formato |

Ninguna prueba se ha ejecutado.

## 7. Montaje

No montar un procesador de Core. Un PC de banco puede usarse después para la puerta A, cuando exista el emisor y una petaca receptora.

## 8. Pendientes

- Elegir módulo con C03.
- Publicar grupo, puerto y payload type.
- Medir pérdida, latencia y recuperación en la red de banco, fuera de loopback.
- Captura Ultranet cuando C02 y C03 existan.

## 9. Referencias

- RFC 3550: https://www.rfc-editor.org/rfc/rfc3550
- RFC 3190: https://www.rfc-editor.org/rfc/rfc3190
- Plan maestro, secciones 3 y 5

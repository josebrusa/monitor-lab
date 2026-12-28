# Firmware MPL

Implementación de banco del generador, el emisor RTP, el receptor, el búfer, la mezcla y el limitador.

Grupo, puerto, payload type y SSRC se pasan por argumento. No hay valores de red publicados todavía.

No incluye ALSA, ASRC adaptativo, FPGA ni watchdog físico. La salida de línea no está conectada.

## Compilar y probar

```sh
cmake -S firmware -B firmware/build
cmake --build firmware/build
ctest --test-dir firmware/build --output-on-failure
```

## Emisor y receptor

```sh
./firmware/build/mpl-receiver 239.1.2.3 5004 96 20
./firmware/build/mpl-sender 239.1.2.3 5004 96 20 1
```

Esos valores son solo argumentos de la prueba local. No son la configuración publicada del Core. El emisor y el receptor usan loopback multicast.

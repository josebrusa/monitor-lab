# MPL-P04 — Detector de continua y desconexión

Contrato: plan maestro MPL v2.0 y prompt MPL-P04. Diseño conceptual. Sin auriculares.

## 1. Alcance

Vigilar L y R, distinguir continua de audio normal, y abrir un elemento independiente del amplificador.

Al arrancar y sin alimentación, la salida queda desconectada. Mientras el fallo persiste, no se reconecta.

## 2. Elemento de desconexión

Candidato de principio: contacto normalmente abierto, en serie con cada salida, después del amplificador y antes del jack.

Sin alimentación, el contacto queda abierto. El amplificador apagado no basta: P03 puede apagar el TPA6132A2, y P04 sigue siendo un corte aparte.

Relé, referencia, resistencia de contacto, ruido y distorsión quedan pendientes. No se elige modelo sin hoja de la revisión.

## 3. Detector

El detector es analógico y mira cada canal. Un filtro lento separa continua de audio. El umbral y el tiempo no se inventan.

El plan maestro pide justificar umbrales y respuesta a graves. Esa justificación necesita:
- nivel máximo de audio en la salida, que P02 aún no ha cerrado;
- frecuencia grave mínima que debe pasar;
- tensión de continua que se considera fallo;
- tiempo de apertura.

Hasta tener esos números, el detector queda como bloque con entradas L y R, salida de fallo hacia P03 y estado por defecto de fallo.

La inyección de prueba se hace con fuente limitada y carga artificial, canal por canal.

## 4. Esquema

```text
TPA6132A2 OUTL ---- detector L ---- contacto NA ---- jack, punta
TPA6132A2 OUTR ---- detector R ---- contacto NA ---- jack, anillo
Masa ---------------------------------------------- jack, cuerpo

Fallo L o fallo R ---- P03 ---- abre contactos y apaga EN
Sin alimentación ---- contactos abiertos
```

El jack TRS con retención pertenece a P06. P04 solo exige masa común y corte antes del jack.

## 5. Criterios de aceptación

| ID | Criterio |
|---|---|
| P04-T1 | Sin alimentación, L y R abiertos |
| P04-T2 | Continua inyectada en L abre la salida |
| P04-T3 | Continua inyectada en R abre la salida |
| P04-T4 | Audio normal, dentro del nivel de P02, no abre por un grave |
| P04-T5 | El fallo no reconecta mientras persiste |
| P04-T6 | Resistencia, ruido y distorsión del contacto medidos |

Ninguna prueba se ha ejecutado.

## 6. Montaje

No montar. No hay umbral, ni relé, ni P02 cerrado.

## 7. Pendientes

- Umbral de continua y tiempo de detección.
- Respuesta a graves.
- Referencia del contacto normalmente abierto.
- Transitorio al abrir y al cerrar.
- Consumo de bobina o del elemento equivalente.

## 8. Referencias

- Plan maestro, sección 4
- Prompt MPL-P04
- MPL-P02 y MPL-P03

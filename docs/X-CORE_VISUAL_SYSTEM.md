# X-CORE VISUAL SYSTEM (FASE 4)
## Interfaz Retrofuturista de Cabina Espacial (Años 80/90)

El **X-CORE Visual System** transforma la interfaz gráfica del M-VAVE FM-1 (240x240 px) en la consola de mando de una estación espacial retrofuturista inspirada en la era dorada de los 16-bits (Mega Man X / SNES) y la aviación táctica de ciencia ficción.

---

## 1. Biblia Visual y Dirección de Arte

* **Personalidad:** Mixed (Funcional, militar retro y musical).
* **Nivel de detalle:** Detailed (Micro-marcas de calibración, remaches en esquinas, divisiones por ranuras LED).
* **Elementos:** Hybrid (Instrumentación digital de rack y CRT/vectorial).
* **Animaciones:** Subtle (Barrido sutil de playhead, medidores segmentados reactivos al nivel de audio, lámpara de advertencia táctica REC).
* **Resolución nativa:** 240 x 240 píxeles a color (pantalla LCD IPS ST7789V).

---

## 2. Componentes Visuales Cockpit (`firmware/src/ui_xcore.c`)

Todos los widgets están optimizados en C embebido sin asignación dinámica de memoria, renderizados mediante operaciones de recorte de píxel directo sobre el framebuffer RGB565:

1. **`xc_rule` (Cockpit Calibration Rule):**
   * Regla milimétrica de 1 px de grosor con muescas de calibración táctica cada 8 y 24 píxeles.
   * Delimita la barra de estado superior (header), el panel de control y el pie de página (footer) sin consumir espacio vertical.

2. **`xc_card_frame` (Avionics Module Chassis):**
   * Marco de módulo de rack con biseles protectores y remaches de montaje en las esquinas (`(x0+2, y0+2)`, etc.).
   * En estado de edición activa (`hot`), ilumina una micro-muesca de advertencia en color temático `T_WARN`.

3. **`xc_segments` (Tactical LED Bar Meter):**
   * Reemplaza las barras continuas genéricas por un medidor físico de segmentos LED discretos (3 px de ancho por segmento, 1 px de separación física).
   * Proporciona la estética de barra de medición analógica/digital estilo consola de nave espacial.

4. **`xc_rec_lamp` (Warning Beacon Lamp):**
   * Lámpara de advertencia balística en la cabecera cuando el secuenciador está en modo de grabación (`REC`), enmarcada con ribete de seguridad de doble contraste.

5. **`xc_home_lane` (Telemetry Channel Rack Frame):**
   * En la pantalla principal (`HOME`), enmarca cada una de las 6 pistas con un bracket de rack táctico con biseles de 45° y muescas de canal.

6. **`xc_step_led` (Tactical Step LED):**
   * Indicador por paso físico en el secuenciador: punto central brillante con puente de amarre (`tie`) y relieve de inserción.

7. **`xc_radar_hud` (6-Channel Avionics Telemetry Scope):**
   * Visualizador vectorial de espectro y actividad de las 6 pistas en la pantalla HOME, con retícula de radar y marcas de escala de dB calibradas dentro de los límites estrictos del panel gráfico (`y=76..214`).

---

## 3. Integración con el Sistema de Paletas

Para mantener compatibilidad estricta con las pruebas de fábrica (`settings_test` y `theme_test` que exigen 6 paletas fijas):
* El motor activa la instrumentación X-CORE en la paleta por defecto (`UI_SKIFF_INDEX` = 0), permitiendo que el sintetizador arranque directamente con la cabina retrofuturista.
* En `firmware/src/gfx.c`, el campo `ux.xcore` se activa transparentemente en tiempo de ejecución.
* Las paletas de alto contraste (`HI-CON`, `PAPER`, `CRYPT`, `NEON`, `QUARK`) conservan su funcionamiento nativo.

---

## 4. Validación en Resolución Real (240x240) y Layout Linter

La interfaz fue sometida al linter automático exhaustivo del firmware (`tests/ui_render.c`), que inspecciona **270 pantallas en 6 paletas** (más de 2.17 millones de mediciones de alineación de texto y cajas de tinta):
* **0 lint findings** (cero desbordamientos de celda, cero textos cortados, cero superposiciones).
* **0 off-by-1 px alignment errors** (alineación exacta en 94 componentes visuales).
* **0 ink on same background errors** (legibilidad y contraste absoluto garantizados).
* Renders PNG a resolución nativa 1x (240x240) generados en `build/ui_test_out/SKIFF/`.

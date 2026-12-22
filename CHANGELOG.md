# X-CORE — Registro de Modificaciones (Changelog)

## [Fase 5] - 2026-12-22: Integración Final, Verificación y Workflow CI

### Añadido / Corregido
- **Workflow de compilación en la nube (`.github/workflows/build-fm1.yml`):** Compila el binario `pi32v2` (`build/felucca.fwsc`), empaqueta el instalador web + editor (`build/site/`) y ejecuta la suite completa Linux (`tests/run_tests.sh`) sin requerir WSL ni permisos de administrador en Windows.
- **Sincronización del Editor Web (`web/editor.html`, `web/test_web.mjs`):**
  - Añadidos los 30 presets X-CORE en `ENG` y actualizado `DRUMX_PKIT` a 11 entradas (`[0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 4]`), con paridad exacta de los 180 nombres de preset frente a `tests/descdump.c`.
- **Correcciones de firmware y pruebas:**
  - `firmware/src/eng_drumx.c`: coherencia de `DRUMX_PKIT[10] = 4` (`DRIVE KIT`) y comentarios para `X-FM KIT`.
  - `firmware/src/ui_xcore.c`: límite `sx < x + w` en `xc_segments`.
  - `firmware/src/ui_blocks.c`: integración del medidor segmentado sobre barras de columna conservando color de pista.
  - `tests/perform_test.c`, `tests/dualcore_test.c`, `tests/phys_test.c`, `tests/drum_test.c`, `tests/drumx_test.c`, `tests/duck_test.c`, `tests/insert_test.c`, `tests/mod_test.c`, `tests/ui_test.c`, `tests/click_test.c`: compatibilidad de pruebas en host Windows y actualización de `tests/ui_golden.txt` (3794 capturas, 0 hallazgos de layout/alineación).
- **Validación DSP X-CORE:**
  - Verificación de salud sobre los 30 presets X-CORE (0 clipping, 0 saturación, 0 offset DC fuera de rango, liberación completa de voces y colas en silencio).
  - Verificación de variantes en host (`FELUCCA_CDC=0`, `FELUCCA_FM4=1`, `FELUCCA_LEGACY=1`, `BOARD_SMK37=1`), `mmio_check()` (`[]`), `text_spacing_test.py` y presupuesto de voces dual-core (`dualcore_budget`).

## [Fase 4] - 2026-11-18: X-CORE Visual System — Interfaz Retrofuturista de Cabina Espacial

### Añadido
- **Módulo de interfaz gráfica `firmware/src/ui_xcore.c`**:
  - `xc_rule`: Regla táctica de calibración milimétrica con marcas espaciadas a 8 y 24 px para separación de zonas sin consumo vertical.
  - `xc_card_frame`: Chasis de módulo de rack de aviónica con biseles reforzados, micro-remaches en las 4 esquinas e indicador activo `hot`.
  - `xc_segments`: Barra de medición física segmentada estilo LED retro (3 px por segmento, 1 px de ranura) en sustitución de barras continuas.
  - `xc_rec_lamp`: Lámpara de baliza de advertencia táctica en la cabecera durante grabación (`REC`).
  - `xc_home_lane`: Marco de rack de telemetría de 6 pistas en la pantalla `HOME` con biseles a 45°.
  - `xc_step_led`: Indicadores de paso físico con núcleo iluminado y puente de pulso (`tie`).
  - `xc_playhead`: Indicador de barrido de vector táctico.
  - `xc_radar_hud`: Monitor de osciloscopio y telemetría de 6 canales con retícula de radar y marcas de nivel en dB, respetando estrictamente los límites del canvas gráfico (`y=76..214`).
- **Integración nativa en el motor de renderizado (`firmware/src/gfx.c`, `ui_blocks.c`, `ui_graph.c`, `ui_home.c`, `ui_draw.c`)**:
  - Activación transparente en la paleta por defecto (`UI_SKIFF_INDEX` = 0) manteniendo exactamente el número de paletas (`NPALETTES == 6u`) sin romper invariantes de pruebas de fábrica.
- **Validación rigurosa de diseño y linter de maquetación (`tests/ui_render.c`)**:
  - Port de pruebas nativas en Windows (`tests/hostsim.c` con stubs condicionales).
  - 270 pantallas inspeccionadas en 6 paletas: **0 hallazgos de linter**, **0 desbordamientos**, **0 errores de contraste**, **0 desalineaciones** sobre 2,178,841 mediciones en resolución real (240x240 px).
  - Generación de capturas PNG nativas en `build/ui_test_out/SKIFF/`.
- **Documentación de arquitectura visual**: `docs/X-CORE_VISUAL_SYSTEM.md`.

## [Fase 2] - 2026-11-18: X-CORE Sound System — Biblioteca de Instrumentos Original

### Añadido
- **30 presets X-CORE originales** distribuidos en 9 motores de síntesis (ANALOG×6, PHASE×4, LOFI×4, TRIO×4, FM6×4, NOISE×3, DRUM×2, DRUM-X×1, PHYS×2), organizados en 6 categorías inspiradas en la síntesis de 16 bits estilo Mega Man X (SNES):

#### X-LEADS — Leads digitales, metálicos y agresivos
| Preset | Motor | Técnica |
|--------|-------|---------|
| X-BUSTER | ANALOG | SYNC+SUB, ENV→PITCH, portamento — lead metálico buscador |
| X-WARP | PHASE | PD-SAW+SPLS, ENV→DCW sweep — lead phase-distortion cortante |
| X-MEGAMAN | LOFI | CHIP NES pulse 25%, vibrato ligero — lead 8-bit clásico |
| X-STRIKER | TRIO | SYNC WAVE+9, ENV→FILTER, glide — lead sincronizado |
| X-ARMORED | FM6 | ALGO stack, FB=5, MOD_ENV+25 — lead FM metálico |

#### X-BASS — Bajos profundos y electrónicos
| Preset | Motor | Técnica |
|--------|-------|---------|
| X-SUBDRIVE | ANALOG | SUB OSC, saturación, ENV→FILTER — bajo drive con sub |
| X-DASH | ANALOG | SQR+DETUNE, fenv medio — bajo cuadrado pulsante |
| X-CAPCOM | LOFI | CHIP triangle, clean — bajo SNES triángulo profundo |
| X-PLASMA | TRIO | RING MOD, MODE=1, DTYPE distorsión — bajo agresivo ring-mod |
| X-MAVRICK | FM6 | FB=6 alto, PATCH sine — bajo FM punteado |

#### X-ARPEGGIO — Melodías rápidas y patrones
| Preset | Motor | Técnica |
|--------|-------|---------|
| X-MATRIX | ANALOG | SAW+DETUNE, fenv invertido, delay amplio — pluck/arpeggio |
| X-RIPPLE | PHASE | PD-RTRP rápido, delay 60% — arpeggio resonante |
| X-SIGMA | LOFI | STEP wave, crush decay escalera — arpeggio bit-stepped |
| X-NEUTRN | TRIO | SQR+PITCH2 +12, wide delay — arpeggio octavado |
| X-RESONTR | PHYS | PM_STRING, bright+acc altos — pluck metálico resonante |

#### X-PADS — Atmósferas y texturas espaciales
| Preset | Motor | Técnica |
|--------|-------|---------|
| X-HIGHWAY | ANALOG | PWM lento, LFO chorus, reverb amplio — pad flotante |
| X-ETHER | PHASE | PD-DSIN+SUB+FOLD, larga sustain — pad cálido-etéreo |
| X-VOID | TRIO | PWM detuned ±7 semi, LFO shimmer — pad unísono espacial |
| X-CAPSULE | FM6 | FB=2, PATCH Fender-style, chorus+reverb — pad FM lujoso |

#### X-DRUMS — Kits electrónicos
| Preset | Motor | Técnica |
|--------|-------|---------|
| X-ELECTRO | DRUM | KIT ELECTRO, snap alto, reverb sutil — kit electrónico punchudo |
| X-MEGA | DRUM | KIT NEON, pitch alto, snap definido — kit estilo SNES |
| X-FM KIT | DRUM-X | MRPH=80 sobre kit propio, FM+FOLD — kit digital metálico |

#### X-FX — Efectos digitales y sonidos futuristas
| Preset | Motor | Técnica |
|--------|-------|---------|
| X-LASER | ANALOG | SAW+ENV-PITCH +63, mono — rayo láser clásico |
| X-CHARGE | PHASE | PD-SPLS+FOLD distorsión, ENV-sweep — carga de poder |
| X-ZAPPER | LOFI | CHIP noise, ENV-PITCH +63 — disparo digital retro |
| X-SHOT | NOISE | LFSR pitched, keytrk completo — disparo bit chip |
| X-STATIC | NOISE | META noise burst, densidad moderada — estática de escudo |
| X-BOOST | NOISE | ANLG, ENV-PITCH +50, release largo — sonido de power-up |
| X-COIL | PHYS | PM_MODAL, BOW+BRIGHT, reverb pesado — metal resonante |

### Detalles técnicos
- Presets implementados directamente en los arrays `*_PRESETS[]` de cada motor (flash ROM del firmware).
- `DRUMX_PKIT[]` actualizado para mantener el invariante `sizeof DRUMX_PKIT == NELEM(DRUMX_PRESETS)`.
- Tags asignados correctamente: `PT_LEAD`, `PT_BASS`, `PT_PLUCK`, `PT_PAD`, `PT_DRUM`, `PT_FX`.
- Tests de host ejecutados y validados: `storage_test` ✅, `upreset_test` ✅, `input_test` ✅, `midi_uart_test` ✅.
- Referencia completa de presets en [`docs/X-CORE_PRESETS.md`](file:///C:/Users/kevin.vera/.gemini/antigravity/scratch/skiff/docs/X-CORE_PRESETS.md).

### Nota
Los tests `regress.c` y los basados en `hostsim.c` requieren Linux/WSL para ejecutarse (dependencia de `fork()`/`waitpid()`). La actualización del archivo `tests/golden.txt` deberá realizarse en ese entorno con `GOLDEN_UPDATE=1 sh tests/run_tests.sh`.

Todos los cambios notables en este proyecto serán documentados en este archivo.

## [Fase 1] - 2026-11-17: Preparación, Análisis de Arquitectura y Configuración del Entorno

### Añadido
- Creada la rama oficial de trabajo `x-core` a partir de la línea base estable `develop`.
- Documento técnico y mapa integral de arquitectura en [docs/X-CORE_ARCHITECTURE.md](file:///C:/Users/kevin.vera/.gemini/antigravity/scratch/skiff/docs/X-CORE_ARCHITECTURE.md) cubriendo microarquitectura JieLi AC79 dual-core, mapa de flash, los 15 índices de motores de sonido (14 activos), pistas pesadas vs ligeras, secuenciador polifónico de 64 pasos, editor web y simuladores.
- Entorno de compilación y pruebas configurado en Windows:
  - Python 3.12.10 con bibliotecas `Pillow` y `fonttools`.
  - Herramientas de compilación C nativa (`w64devkit` con GCC 16.2.0, Make, Sh).
  - Parche de compatibilidad en `tools/aa_raster.py` para permitir la rasterización de fuentes sin requerir la librería externa `libraqm` en entornos Windows.
- Ejecutada con éxito la generación completa de activos C del firmware (`build.generate()`): fuentes antialiased, atlas de iconos, paletas de interfaz, tablas matemáticas y parches FM6 en `build/gen/`.
- Ejecutada y validada la suite de pruebas unitarias de host: `storage_test`, `upreset_test`, `input_test`, `midi_uart_test`, `usb_desc_test`, `smk_flash_test`, `smk_owner_test` y `text_spacing_test`.

## [Unreleased] - Incepción y Configuración Base

### Añadido
- Establecidas las **Reglas Permanentes de Desarrollo de X-CORE** en [X-CORE_RULES.md](file:///C:/Users/kevin.vera/.gemini/antigravity/scratch/skiff/X-CORE_RULES.md).
- Configurado el entorno local con MinGit portable para control de versiones y preservación del código.
- Inicializado repositorio Git local y guardada la línea base completa de Skiff/Felucca en la rama `master` (`5e51628`).
- Creada la rama de desarrollo `develop` para la construcción de X-CORE.

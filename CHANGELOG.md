# X-CORE — Registro de Modificaciones (Changelog)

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

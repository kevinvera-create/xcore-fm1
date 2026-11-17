# X-CORE — Registro de Modificaciones (Changelog)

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

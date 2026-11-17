# X-CORE — Arquitectura del Sistema y Análisis Técnico

**Proyecto:** Firmware X-CORE para M-VAVE FM-1 (y SMK-37 Pro)  
**Línea base:** Skiff v2.7 (commit `b257ddf`) / Felucca 1.1.5 (con extensiones de Felucca 1.6.1)  
**Licencia:** GPL-3.0-only  
**Fecha de auditoría:** 17 de noviembre de 2026  

---

## 1. Visión General del Proyecto X-CORE

X-CORE es un firmware personalizado y optimizado para el sintetizador y groovebox de seis pistas **M-VAVE FM-1** (así como la serie de teclados controladores **SMK-37 Pro / Elite / MKE-P37**). 

Su propósito es transformar el dispositivo en un entorno integral de producción musical con estética de estudio retrofuturista (*cockpit* espacial), priorizando una interfaz limpia, legible y sin amontonamientos, estabilidad rigurosa de hardware y máximo aprovechamiento de la computación dual-core del procesador.

---

## 2. Hardware y Microarquitectura

### 2.1 Unidad de Procesamiento (MCU)
* **Fabricante / Familia:** JieLi Technologies, serie **AC79** (específicamente **AC79NN / WL82**).
* **Arquitectura de CPU:** `pi32v2` (RISC de 32 bits, dual-core simétrico).
* **Frecuencias de Reloj:**
  * **360 MHz:** Frecuencia por defecto configurada desde la etapa de arranque (*boot stage*).
  * **320 MHz:** Frecuencia nominal certificada por JieLi, conmutada dinámicamente ajustando PLL y retardos de memoria flash (`hal/fm1_clk320.h`).
* **Multiprocesamiento:**
  * **Core 0:** Bucle principal de control, gestión de interfaz de usuario (pantalla LCD, lectura de potenciómetros analógicos, botones y encoders), secuenciador, pila USB y gestión de flash.
  * **Core 1:** Coprocesador DSP de renderizado de audio en paralelo (`hal/fm1_cpu1.S`, `firmware/src/fx.c`), balanceando los bloques de mezcla y elevando el presupuesto de polifonía de 8 a 16 voces simultáneas.

### 2.2 Memoria y Almacenamiento Flash
* **Memoria Flash SPI:** 8 MB (o 16 MB en revisiones de hardware recientes como UC25HQ80).
* **Mapa de Particiones y Regiones:**
  * `0x000000 - 0x003FFF`: Bootloader SPL oficial de fábrica.
  * `0x004000 - 0x09CFFF`: Ranura de aplicación principal del firmware (`felucca.bin`, ejecución directa en XIP `0x02000120`).
  * `0x09D000 - 0x0BAFFF`: Área de memoria virtual de datos (`FL_DATA`): proyectos (SKF3), presets de usuario (32 slots), ajustes globales y autosave.
  * `0x0BB000 - 0x0BFFFF`: Staging para actualización OTA (`loader/ota.bin`, archivo `usb_hid_ota.bin`).
  * `0x0C2000 - 0x0E9FFF`: Memoria extendida de usuario (`USRFLASH`):
    * `0xC2000 - 0xD5FFF`: Muestras de usuario (`USR1` a `USR3`, 80 KB).
    * `0xD6000 - 0xE9FFF`: Pool de 64 patrones compartidos (20 sectores protegidos contra fallos de alimentación).

### 2.3 Periféricos Físicos de Entrada y Salida
* **Pantalla:** LCD TFT a color (controlador ST7789V / ILI9341, interfaz SPI de alta velocidad a 45 MHz DMA), resolución 240x240 o 320x240.
* **Potenciómetros:** 4 controles analógicos continuos (`K1`, `K2`, `K3`, `K4`) leídos mediante ADC interno de 10 bits.
* **Encoders Rotativos:** 3 encoders con pulsador integrado:
  * `ALGORITHM`: Selección y enfoque de pista activa (T1–T6).
  * `PRESETS`: Navegación de sonidos, presets, cursor de pasos en piano roll y selección en listas.
  * `SELECT`: Cambio ordenado de páginas dentro de la familia activa.
* **Teclado e Iluminación:**
  * Matriz física de teclas con soporte de pulsaciones rápidas, debounce por software y filtrado de rebotes.
  * LEDs con modulación PWM individual: respiración suave (*breathe*), iluminación tenue (*glow*) para lectura en cabina oscura, y retroalimentación de estado.
* **Comunicaciones y Audio:**
  * **USB:** Dispositivo compuesto con soporte UAC (USB Audio Class 1.0 estéreo a 44.1 kHz o 48 kHz con remuestreador por hardware/software) y USB MIDI bidireccional.
  * **TRS MIDI IN:** Entrada serie UART con parser de mensajes estándar, reloj y SysEx.

---

## 3. SDK y Cadena de Compilación

### 3.1 SDK Oficial
* **Nombre:** JieLi AC79 AIoT SDK (`fw-AC79_AIoT_SDK`).
* **Versión probada:** Rama `AC79NN_SDK_V1.2.1_2023-12-13`.
* **Archivos indispensables:** `uboot.boot`, `cfg_tool.bin` y `cfg/eq_cfg_hw.bin`.

### 3.2 Cadena de Herramientas para Microcontrolador (Cross-Toolchain)
* **Compilador:** JieLi Clang 4.0.1 adaptado para la arquitectura `pi32v2`.
* **Plataforma nativa del toolchain:** Exclusivamente binarios para Linux x86-64.
* **Estrategia multiplataforma:**
  * En Linux: Ejecución nativa.
  * En macOS / Windows: Contenedor Docker `debian:bookworm-slim` o subsistema WSL mediante `wsl-build.sh`.

### 3.3 Herramientas de Compilación y Empaquetado
* `tools/build.py` / `build.sh`:
  * Genera las fuentes tipográficas y atlas de iconos (`gen_aa_font.py`, `gen_aa_icons.py`).
  * Genera tablas matemáticas y parches FM6 (`gen_tables.py`, `gen_fm6_patches.py`).
  * Compila el cargador de arranque OTA (`firmware/loader/`).
  * Compila la aplicación principal del firmware (`firmware/src/`).
  * Verifica tamaños de sección y reglas de acceso directo a registros (`mmio_check`).
  * Empaqueta el archivo final instalable `.fwsc` mediante `tools/fm1pkg_make.py` (firmware cifrado en formato contenedor UFW de JieLi).

### 3.4 Entorno de Desarrollo Local en Windows (Configurado para X-CORE)
* **Control de Versiones:** MinGit portable v2.56.1 integrado en el entorno de usuario.
* **Intérprete Python:** Python 3.12.10 con bibliotecas `Pillow` y `fonttools`.
* **Compilador de Host y Pruebas:** GCC 16.2.0 (mediante `w64devkit` portable con herramientas POSIX/Make/Sh).
* **Parche de Compatibilidad de Fuentes:** Adaptado `tools/aa_raster.py` para soportar rasterización en Windows sin requerir bibliotecas nativas adicionales (`libraqm`).

---

## 4. Motores de Sonido (Sound Engines)

La arquitectura define 15 índices de motores en la tabla `ENGINES` (`firmware/src/engines.c`), de los cuales **14 están activos y visibles** para el usuario:

| Índice | Identificador | Archivo Fuente | Descripción y Tecnología |
| :---: | :--- | :--- | :--- |
| `0` | `ANALOG` | `eng_analog.c` | Síntesis analógica virtual clásica (formas de onda con antialiasing, filtro ladder / SVF). |
| `1` | `DIGITAL` | `eng_digital.c` | *Retirado por defecto*. FM de 4 operadores. Sus patches se convierten automáticamente a FM6 mediante `fm4_convert.c`. |
| `2` | `PHASE` | `eng_phase.c` | Síntesis de distorsión de fase (inspirada en la serie Casio CZ). |
| `3` | `LOFI` | `eng_lofi.c` | Síntesis de estilo chiptune / 8-bit con reducción de tasa y bits. |
| `4` | `SAMPLE` | `eng_sample.c` | Reproductor de muestras CC0 (piano, cuerdas, vientos) con compresión ADPCM. |
| `5` | `FORMANT` (`VOICE`) | `eng_formant.c` | Síntesis de modelado de formantes y tracto vocal. |
| `6` | `TRIO` | `eng_trio.c` | Arquitectura de tres osciladores con desafinación estéreo y modulación cruzada. |
| `7` | `WHEEL` | `eng_wheel.c` | Simulación de órgano de rueda fónica (*tonewheel*) estilo Hammond con barras armónicas (*drawbars*). |
| `8` | `GRAIN` | `eng_grain.c` | Síntesis granular en tiempo real sobre búferes de audio. |
| `9` | `PHYS` | `eng_phys.c` | Modelos de física acústica (resonadores de cuerda, membranas y barras de DaisySP). |
| `10` | `DRUM` | `eng_drum.c` | Batería analógica de 8 carriles (Kick, Snare, HiHats, Toms, etc.) y kits de usuario (`USR1`–`USR3`). |
| `11` | `NOISE` | `eng_noise.c` | Generador de ruido complejo con filtros resonantes multimodo. |
| `12` | `FM6` | `eng_fm6.c` | Síntesis FM auténtica de 6 operadores (port de MSFA / Yamaha DX7, algoritmos 1 al 32). |
| `13` | `SLICE` | `eng_slice.c` | Motor de rebanado de bucles de audio rítmicos (*breakbeats*) con control de corte y transitorios. |
| `14` | `DRUMX` | `eng_drumx.c` | Batería FM avanzada con 8 voces independientes (port de JIANT FM). |

### 4.1 Asignación de Recursos: Pistas Pesadas vs Ligeras
* **Pistas Pesadas (T1 a T4, `NHEAVY = 4`):** Disponen de una unión compartida de memoria de audio de ~48 KB (`eng_mem_t`). Tienen acceso a **todos** los motores sin excepción, incluidos los modelos físicos (`PHYS`) y la síntesis granular (`GRAIN`).
* **Pistas Ligeras (T5 y T6):** Disponen de un bloque de memoria reducido (`eng_lite_t` de ~1.8 KB). No pueden alojar `PHYS` ni `GRAIN`.

---

## 5. Secuenciador y Flujo de Composición

* **Pistas:** 6 pistas simultáneas independientes (`NTRK = 6`, `NPART = 6`).
* **Patrones:** 64 pasos por patrón con resolución polifónica (hasta 4 notas por paso, ligaduras por nota `step_ties`).
* **Pool Compartido:** Búfer global de 64 patrones (`01` al `64`) reutilizables entre proyectos.
* **Microtiming y Expresión:**
  * `NUDGE`: Desplazamiento temporal de precisión de -32 a +31 en 64avos de paso.
  * `RATCHET` y `FLAM`: Repeticiones de golpe por paso (x1 a x4 y golpe anticipado flam).
  * `FEEL`: Probabilidad de disparo (1–100%) y condiciones trigonométricas avanzadas (`1:2`, `2:2`, `FILL`, etc.).
  * `DIR`: Modos de dirección de transporte: Forward (FWD), Reverse (REV), Ping-Pong (PING) y Random (RAND).
* **Modo Canción y Listas (Song Mode):**
  * Cada pista posee una lista de 16 bloques (`A` a `P`).
  * Cada bloque permite especificar el patrón a reproducir, el número de repeticiones (`REPS` 1x–16x) o encadenamiento continuo (`CHAIN`).
  * Permite asignar cambios de sonido automáticos por paso de canción (`SET SOUND`) y pausas sincronizadas (`REST`).
* **Parameter Locks:** 64 registros de automatización global compartidos entre las 6 pistas.

---

## 6. Editor y Simulador

### 6.1 Editor Web (`web/editor.html`)
* Aplicación web conectada por Web MIDI (Chrome / Edge).
* Control bidireccional de parámetros, edición gráfica de pistas de batería, piano roll para notas, edición de operadores y algoritmos FM6, y gestión de copias de seguridad de flash.
* **Screen Cast (`panel.js`):** Visualización en alta resolución de la pantalla física del FM-1 en tiempo real.

### 6.2 Simuladores
* **Simulador WebAssembly (`web/emu/`):**
  * Compilado mediante Emscripten (`felucca_web.c` -> `felucca.wasm`).
  * Ejecuta el código C nativo del firmware sobre un AudioWorklet web, emulando la pantalla, encoders y botones en el navegador.
* **Simulador de Host (`tests/hostsim.c`):**
  * Emulador nativo para pruebas automatizadas de audio y verificación de consumo de CPU/instrucciones.

---

## 7. Estado de Verificación y Entorno Preparado

* **Rama activa:** `x-core` (creada a partir de la línea base estable `develop`).
* **Pruebas de host superadas con éxito en Windows:**
  * `storage_test` (persistencia en Flash, integridad A/B y tolerancia a fallos).
  * `upreset_test` (serialización, banco de presets de usuario y compatibilidad de versiones).
  * `input_test` (debounce de teclas, encoders rotativos y patrones de respiración de LEDs).
  * `midi_uart_test` (parser MIDI serie y traducción a paquetes USB).
  * `usb_desc_test` (descriptores de audio USB CDC/UAC y compatibilidad con sistemas operativos).
  * `smk_flash_test` y `smk_owner_test` (seguridad de memoria y zonas de almacenamiento).
  * `text_spacing_test` (espaciado y métricas de fuentes de pantalla).
* **Generación de activos:**
  * Fuentes bitmap, atlas de iconos, paletas de colores, tablas de ondas y estructuras de parches compiladas y verificadas en `build/gen/`.

El entorno queda completamente listo para iniciar la implementación de **X-CORE**.

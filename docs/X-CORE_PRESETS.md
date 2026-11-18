# X-CORE Sound System — Referencia de Presets

> Inspiración: **Mega Man X** (Super Nintendo, 1993) — síntesis 16 bits, SPC700, estética digital metálica.  
> Firmware: **Skiff v2.7 / Felucca 1.1.5** · Hardware: **M-VAVE FM-1**  
> Todos los presets son originales. Implementados en ROM del firmware como factory presets.

---

## Convenciones

| Campo | Descripción |
|-------|-------------|
| `e[0..7]` | Parámetros de motor (engine-specific) |
| `env[4]` | ATK · DEC · SUS · REL (0–127) |
| `fenv` | ENV → FILTER (−64..+63) |
| `mono` | 1 = MONO/LEGATO · 0 = POLY |
| `fx[4]` | DIST · CHORUS · DELAY · REVERB (0 = off) |
| `tag` | Categoría: LEAD / BASS / PLUCK / PAD / DRUM / FX |

---

## X-LEADS — Leads digitales, metálicos, brillantes y agresivos

### X-BUSTER · Motor: ANALOG
**Inspiración:** Mega Buster cargado — sonido metálico-brillante con ataque cortante.

```
e[WAVE=5(SYNC), DETUNE=42, MIX=110, NOISE=0, CUTOFF=105, RES=35, ENV-FILT=24, ENV-PIT=64]
env[ATK=2, DEC=70, SUS=105, REL=35]  fenv=22  mono=1
FX: DIST=18, CHORUS=20, DELAY=45, REVERB=25
MORE: ED_SHP=40 (ENV→SHAPE), GLIDE=16 (portamento suave)
```
- Oscilador SYNC activa la sincronización de fase → timbre metálico brillante tipo 16-bit.
- DETUNE=42 (≈33 cents): dos osciladores ligeramente desafinados dan cuerpo sin aliasing.
- ENV→FILTER=22 abre el filtro en el ataque, dando mordida agresiva.
- Portamento GLIDE=16: transiciones legato naturales para leads melódicos.

---

### X-WARP · Motor: PHASE
**Inspiración:** Dash rápido de X — sonido de movimiento veloz, biting.

```
e[WAVE=5(SPLS), WAVE2=0, DCW=75, ENV=100, DETUNE=3, LINE=0, SUB=0, FOLD=0]
env[ATK=2, DEC=68, SUS=110, REL=40]  fenv=0  mono=1
FX: DIST=10, CHORUS=15, DELAY=50, REVERB=20
```
- WAVE=5 (SAW-PULSE en PD): onda con morfología entre sierra y pulso controlada por DCW.
- ENV→DCW=100: el DCW sube con el ataque → el formante se abre de golpe (efecto "biting").
- DETUNE=3 ligero añade movimiento sin desafinar el lead.
- Delay 50% crea eco de una nota que refuerza las corridas rápidas.

---

### X-MEGAMAN · Motor: LOFI
**Inspiración:** Tema principal de Mega Man X — pulse lead clásico NES/SNES.

```
e[CHIP=0(NES), WAVE=0(DUTY), DUTY=32, CRUSH=0, SWEEP=0, VIBRATO=10, ARP=0, TONE=127]
env[ATK=0, DEC=55, SUS=95, REL=25]  fenv=0  mono=1
FX: DIST=0, CHORUS=0, DELAY=40, REVERB=15
```
- CHIP=0: emulación de canal de pulso NES (ciclo de trabajo fijo).
- DUTY=32: ancho de pulso 25% — el tímbre más reconocible del chip 2A03.
- VIBRATO=10: modulación de pitch muy sutil para expresividad musical.
- TONE=127: sin filtrado de paso bajo adicional → sonido limpio y brillante.
- Delay 40% crea efecto de eco de single-tape delay usado en las OST originales.

---

### X-STRIKER · Motor: TRIO
**Inspiración:** Ataque de X con Zero — lead sincronizado, agresivo.

```
e[WAVE=9(sync), PITCH2=9, PITCH3=0, DETUNE=2, MODE=0, CUTOFF=90, RES=32, PW=64]
env[ATK=2, DEC=72, SUS=108, REL=42]  fenv=20  mono=1
FX: DIST=5, CHORUS=12, DELAY=50, REVERB=28
MORE: GLIDE=20
```
- WAVE=9 en TRIO activa el modo de sincronización de osciladores.
- PITCH2=+9 semis: el segundo oscilador sincronizado crea un timbre de "sync lead" clásico.
- ENV→FILTER=20: barrido de filtro controlado por envelope añade ataque agresivo.
- GLIDE=20: portamento para transiciones melódicas legato.

---

### X-ARMORED · Motor: FM6
**Inspiración:** X Armored / bosses — lead FM duro y brillante tipo DX7 modificado.

```
e[ALGO=0, FB=5, MOD_LVL=20, RATIO=2, MOD_ENV=25, VEL_MOD=3, DETUNE=0, PATCH=3]
env[ATK=0, DEC=0, SUS=127, REL=0]  fenv=25  mono=1
FX: DIST=5, CHORUS=15, DELAY=45, REVERB=25
```
- PATCH=3 (FM6 factory patch DX-EP bright): base FM con carácter metálico ya establecido.
- FB=5 (feedback alto): genera armónicos superiores pronunciados → timbre cortante.
- MOD_ENV=25: el envelope de modulación añade un ataque de "click" metálico.
- VEL_MOD=3: sensibilidad a la velocidad → expresividad dinámica en el lead.

---

## X-BASS — Bajos profundos, secuenciados y electrónicos

### X-SUBDRIVE · Motor: ANALOG
**Inspiración:** Bajo sub-electrónico con distorsión controlada.

```
e[WAVE=6(SUB), DETUNE=0, MIX=90, NOISE=0, CUTOFF=65, RES=28, ENV-FILT=90, ENV-PIT=64]
env[ATK=0, DEC=58, SUS=100, REL=25]  fenv=32  mono=1
FX: DIST=35, CHORUS=0, DELAY=5, REVERB=5
```
- WAVE=6 (SUB): oscilador subarmónico a una octava abajo del fundamental → bajo profundo.
- ENV-FILT=90: el filtro se abre con el envelope → slapback sintetizado.
- fenv=32: envelope refuerza el filtro durante el ataque.
- DIST=35: distorsión moderada añade cuerpo sin romper el fundamental.

---

### X-DASH · Motor: ANALOG
**Inspiración:** Bajo pulsante de stage — riff electrónico secuenciado.

```
e[WAVE=1(SQR), DETUNE=8, MIX=64, NOISE=0, CUTOFF=52, RES=55, ENV-FILT=0, ENV-PIT=64]
env[ATK=0, DEC=48, SUS=30, REL=20]  fenv=50  mono=1
FX: DIST=8, CHORUS=0, DELAY=15, REVERB=10
```
- WAVE=1 (SQR): onda cuadrada — bajo grueso con armónicos pares fuertes.
- RES=55: resonancia notable crea el quack característico de bajo electrónico.
- fenv=50 alto: envelope sube el filtro agresivamente → ataque con "boing".
- Sustain corto (SUS=30): ideal para líneas de bajo secuenciadas staccato.

---

### X-CAPCOM · Motor: LOFI
**Inspiración:** Canal de triángulo SNES/NES — bajo profundo limpio sin armónicos.

```
e[CHIP=0, WAVE=1(TRI), DUTY=64, CRUSH=0, SWEEP=0, VIBRATO=0, ARP=0, TONE=100]
env[ATK=0, DEC=50, SUS=80, REL=20]  fenv=0  mono=1
FX: DIST=0, CHORUS=0, DELAY=8, REVERB=5
```
- WAVE=1 (triángulo): canal triángulo del NES 2A03 — bajo sin aliasing.
- Sin CRUSH, sin SWEEP: sonido purísimo que no distorsiona en registros bajos.
- TONE=100: filtro abierto pero con ligero roll-off de agudos para naturalidad.
- Delay 8%: sutil eco que da espaciosidad sin enturbiar las notas graves.

---

### X-PLASMA · Motor: TRIO
**Inspiración:** Riff de lava/electricidad — bajo con ring modulation agresivo.

```
e[WAVE=13(ring), PITCH2=0, PITCH3=19, DETUNE=7, MODE=1, CUTOFF=60, RES=70, PW=64]
env[ATK=0, DEC=50, SUS=50, REL=20]  fenv=35  mono=1
FX: DIST=60, CHORUS=0, DELAY=5, REVERB=8
MORE: DTYPE=1 (Wavefold), DTONE=-15
```
- WAVE=13: ring modulation de los tres osciladores → sidebands inarmónicas.
- MODE=1: el segundo modo de TRIO añade el tercer oscilador en ring.
- DTYPE=1 (Wavefold): plegamiento de onda antes del filtro → distorsión controlada.
- DIST=60: compresión saturatione amplia — bajo con carácter industrial.

---

### X-MAVRICK · Motor: FM6
**Inspiración:** Maverick boss — bajo FM punteado con ataque definitivo.

```
e[ALGO=0, FB=6, MOD_LVL=10, RATIO=0, MOD_ENV=18, VEL_MOD=0, DETUNE=0, PATCH=2]
env[ATK=0, DEC=0, SUS=127, REL=0]  fenv=0  mono=1
FX: DIST=0, CHORUS=0, DELAY=10, REVERB=10
```
- PATCH=2 (FM6 stack sine): base FM con atacante puntual tipo bass FM.
- FB=6 (feedback muy alto): genera ruido de modulación → ataque con "thud".
- RATIO=0: modulador al mismo pitch → enriquece los armónicos sin desafinar.
- MOD_ENV=18: transitorio de modulación corto para click de ataque definitivo.

---

## X-ARPEGGIO — Sonidos rápidos, secuencias y patrones melódicos

### X-MATRIX · Motor: ANALOG
**Inspiración:** Pantalla de datos/cyber — pluck digital con eco notable.

```
e[WAVE=0(SAW), DETUNE=15, MIX=64, NOISE=0, CUTOFF=35, RES=60, ENV-FILT=0, ENV-PIT=64]
env[ATK=0, DEC=52, SUS=0, REL=40]  fenv=58  mono=0
FX: DIST=0, CHORUS=25, DELAY=55, REVERB=30
```
- WAVE=0 (SAW): sierra pura con armónicos ricos para cortes de filtro notables.
- fenv=58: ENV→FILTER muy alto → corte de filtro pronunciado y rápido.
- SUS=0: sin sustain → ideal para plucks y arpeggios.
- Delay 55%: el eco largo imita las repeticiones de arpegiador secuenciado.

---

### X-RIPPLE · Motor: PHASE
**Inspiración:** Agua eléctrica / Stage de Bubble Crab — pluck resonante.

```
e[WAVE=6(RTRP), WAVE2=0, DCW=90, ENV=60, DETUNE=2, LINE=0, SUB=0, FOLD=0]
env[ATK=0, DEC=55, SUS=0, REL=45]  fenv=0  mono=0
FX: DIST=0, CHORUS=10, DELAY=60, REVERB=30
```
- WAVE=6 (RTRP): trapézoide resonante — timbre brillante tipo metalófono.
- DCW=90 alto: fase muy distorsionada → sonido brillante casi percusivo.
- ENV=60: modulación de DCW por envelope crea ataque con caída de formante.
- Delay 60%: eco largo crea efecto "dripping" perfecto para arpeggios rápidos.

---

### X-SIGMA · Motor: LOFI
**Inspiración:** Sigma/bosses — arpeggio escalonado digital.

```
e[CHIP=4(STEP), WAVE=0, DUTY=40, CRUSH=40, SWEEP=0, VIBRATO=5, ARP=0, TONE=127]
env[ATK=0, DEC=60, SUS=127, REL=50]  fenv=0  mono=0
FX: DIST=0, CHORUS=0, DELAY=45, REVERB=20
```
- CHIP=4 (STEP): oscilador de onda escalonada — sonido tipo S&H digital.
- CRUSH=40: reducción de bit rate → sonido 8-bit estilo old-school.
- SUS=127 con DEC=60: envelope escalonado tipo Ziggurat en la caída.
- Delay 45%: repetición que refuerza el patrón secuenciado.

---

### X-NEUTRN · Motor: TRIO
**Inspiración:** Partícula de energía — arpeggio octavado veloz.

```
e[WAVE=1(SQR), PITCH2=12, PITCH3=0, DETUNE=6, MODE=0, CUTOFF=68, RES=30, PW=40]
env[ATK=0, DEC=60, SUS=0, REL=42]  fenv=40  mono=0
FX: DIST=0, CHORUS=20, DELAY=65, REVERB=22
```
- WAVE=1 (SQR): onda cuadrada clara y brillante.
- PITCH2=+12 semis (una octava arriba): dos voces octavadas → arpeggio con octava automática.
- fenv=40: barrido de filtro rápido da mordida en cada nota del arpeggio.
- Delay 65%: eco amplio simula el delay de un arpegiador de hardware.

---

### X-RESONTR · Motor: PHYS
**Inspiración:** Guitarra resonante metálica — pluck con cuerpo físico real.

```
e[MODEL=PM_STRING, STRUCT=60, BRIGHT=90, DAMP=72, POS=30, ACC=110, BOW=0, EXCITE=20]
env[ATK=0, DEC=100, SUS=127, REL=60]  fenv=0  mono=0
FX: DIST=5, CHORUS=15, DELAY=25, REVERB=40
```
- PM_STRING: modelo físico de cuerda tensada — decay natural realista.
- BRIGHT=90, ACC=110: excitación fuerte y brillante → ataque percusivo con cuerpo.
- POS=30: punto de punteo cerca del puente → más brillante, más metálico.
- Reverb 40%: plato sutil que añade espaciosidad sin difuminar el ataque.

> **Nota:** PHYS solo está disponible en pistas pesadas (T1–T4).

---

## X-PADS — Atmósferas, acordes y texturas espaciales

### X-HIGHWAY · Motor: ANALOG
**Inspiración:** Highway Maverick / Speed Highway — pad flotante viajero.

```
e[WAVE=4(PWM), DETUNE=14, MIX=64, NOISE=0, CUTOFF=78, RES=22, ENV-FILT=0, ENV-PIT=48]
env[ATK=55, DEC=85, SUS=115, REL=80]  fenv=10  mono=0
FX: DIST=0, CHORUS=75, DELAY=30, REVERB=65
MORE: LD_SHP=25 (LFO→SHAPE), LRATE=65 (LFO rate lento)
```
- WAVE=4 (PWM): ancho de pulso modulado → shimmer/coro natural.
- LFO→SHAPE (LD_SHP=25) a LRATE=65: modulación lenta del PWM crea movimiento orgánico.
- CHORUS=75, REVERB=65: procesamiento espacial amplio — pad inmersivo.
- ATK=55: ataque suave que evita clicks y crea entrada natural del pad.

---

### X-ETHER · Motor: PHASE
**Inspiración:** Dimensión etérea / final boss lair — pad misterioso y denso.

```
e[WAVE=3(DSIN), WAVE2=4, DCW=55, ENV=30, DETUNE=8, LINE=0, SUB=55, FOLD=25]
env[ATK=60, DEC=90, SUS=115, REL=85]  fenv=0  mono=0
FX: DIST=0, CHORUS=80, DELAY=20, REVERB=70
```
- WAVE=3 (DOUBLE SINE): doble seno → textura de fase doble suave.
- SUB=55: seno subarmónico añade bajo cálido al pad.
- FOLD=25: wavefolder suave enriquece los armónicos sin aliasing (protegido por ½ FOLD).
- CHORUS=80, REVERB=70: espacio máximo — pad etéreo y envolvente.

---

### X-VOID · Motor: TRIO
**Inspiración:** Área vacía/espacio — pad unísono especial desintonizado.

```
e[WAVE=4(PWM), PITCH2=7, PITCH3=-7, DETUNE=10, MODE=0, CUTOFF=65, RES=20, PW=56]
env[ATK=65, DEC=90, SUS=118, REL=90]  fenv=8  mono=0
FX: DIST=0, CHORUS=90, DELAY=15, REVERB=80
MORE: LRATE=48 (LFO rate moderado)
```
- PITCH2=+7, PITCH3=−7: spread de quinta (+7 y −7 semis) crea acorde de quinta en cada nota.
- CHORUS=90: procesamiento de coro máximo → sonido extraordinariamente ancho.
- LRATE=48: LFO moderado modula sutilmente para movimiento vivo en el pad.
- ATK=65: entrada muy suave, casi de sintetizador de orquestal.

---

### X-CAPSULE · Motor: FM6
**Inspiración:** Cápsula de energía — pad FM exuberante y brillante.

```
e[ALGO=0, FB=2, MOD_LVL=18, RATIO=0, MOD_ENV=5, VEL_MOD=0, DETUNE=35, PATCH=4]
env[ATK=0, DEC=0, SUS=127, REL=0]  fenv=0  mono=0
FX: DIST=0, CHORUS=65, DELAY=25, REVERB=75
```
- PATCH=4 (FM factory pad): base FM con carácter suave y warm.
- FB=2 (feedback bajo): armónicos leves → timbre rico pero no agresivo.
- DETUNE=35: desafinación interna de operadores → shimmer de FM natural.
- CHORUS=65, REVERB=75: procesamiento espacial exuberante para pad envolvente.

---

## X-DRUMS — Bombos, cajas, hi-hats, percusiones y kits electrónicos

### X-ELECTRO · Motor: DRUM
**Inspiración:** Stage industrial/electrónico — kit punchudo y definitivo.

```
e[KIT=7(ELECTRO), PITCH=68, TONE=80, DECAY=55, SNAP=85, ACCENT=110, KICK=0, DRIVE=20]
env[ATK=0, DEC=100, SUS=127, REL=100]  fenv=0  mono=0
FX: DIST=10, CHORUS=0, DELAY=0, REVERB=25
```
- KIT=7 (ELECTRO): kit con timbre digital/electrónico de synth drum.
- SNAP=85: alto — ataque definitivo estilo snare electrónico.
- DRIVE=20: distorsión suave añade carácter sin romper el tono del bombo.
- Reverb 25%: cola sutil de habitación pequeña.

---

### X-MEGA · Motor: DRUM
**Inspiración:** Stage de Mega Man X — kit brillante SNES, tonos altos.

```
e[KIT=4(NEON), PITCH=72, TONE=90, DECAY=50, SNAP=95, ACCENT=110, KICK=0, DRIVE=15]
env[ATK=0, DEC=100, SUS=127, REL=100]  fenv=0  mono=0
FX: DIST=0, CHORUS=0, DELAY=10, REVERB=30
```
- KIT=4 (NEON): kit de síntesis neon/digital — el más cercano al SNES.
- PITCH=72 (C5): tono más alto del bombo → el "thump" pequeño característico del SNES.
- SNAP=95: snap máximo para cajas muy definidas al estilo de Stage 1 de MMX.
- Delay 10%: sutil pre-delay en cajas simula el bounce de las salas de juego arcade.

---

### X-FM KIT · Motor: DRUM-X
**Inspiración:** Kit de síntesis FM — sonidos de drum metálicos tipo DX7.

```
e[MRPH=80, TUNE=68, TONE=85, DECY=55, NOIS=80, FM=50, FOLD=40, DRV=20]
env[ATK=0, DEC=100, SUS=127, REL=100]  fenv=0  mono=0
FX: DIST=8, CHORUS=0, DELAY=15, REVERB=30
```
- MRPH=80: alto morphing hacia timbre FM-sintético → distancia del kit analog.
- FM=50: modulación FM moderada en cada drum voice → carácter metálico digital.
- FOLD=40: wavefolder añade aliasing controlado → sonido retro digital.
- NOIS=80: ruido alto en hi-hats/snares para definición de ataque.
- Usa el kit del proyecto como base; sin nuevo DX_KIT definido.

---

## X-FX — Efectos digitales, disparos, impactos y sonidos futuristas

### X-LASER · Motor: ANALOG
**Inspiración:** Mega Buster disparando — el clásico laser descendente.

```
e[WAVE=0(SAW), DETUNE=0, MIX=64, NOISE=20, CUTOFF=95, RES=70, ENV-FILT=0, ENV-PIT=64]
env[ATK=0, DEC=60, SUS=0, REL=30]  fenv=60  mono=1
FX: DIST=15, CHORUS=0, DELAY=30, REVERB=25
MORE: ED_PIT=63 (ENV→PITCH +63 semis)
```
- ED_PIT=63: ENV→PITCH máximo positivo → la nota sube desde muy abajo al valor real.
- SUS=0, DEC=60: transitorio puro — sonido de disparo sin sustain.
- NOISE=20: pequeña cantidad de ruido añade "zap" de alta frecuencia.
- fenv=60: el filtro también sube con el pitch → efecto sweep completo.

---

### X-CHARGE · Motor: PHASE
**Inspiración:** Carga de Mega Buster — energía acumulándose.

```
e[WAVE=4(SPLS), WAVE2=7, DCW=80, ENV=70, DETUNE=5, LINE=0, SUB=0, FOLD=80]
env[ATK=0, DEC=65, SUS=0, REL=35]  fenv=0  mono=0
FX: DIST=20, CHORUS=5, DELAY=40, REVERB=30
```
- FOLD=80: wavefolder fuerte → distorsión agresiva que imita la energía cargada.
- WAVE=4+7: SAW-PULSE + RTRP alternados → timbre que cambia con cada ciclo.
- ENV=70: el envelope de DCW sube durante el ataque → sweep de formante ascendente.
- DIST=20: saturación adicional post-fold para impacto máximo.

---

### X-ZAPPER · Motor: LOFI
**Inspiración:** Z-Saber/Zapper — disparo digital retro estilo 8-bit.

```
e[CHIP=2(NOISE), WAVE=0, DUTY=90, CRUSH=0, SWEEP=50, VIBRATO=0, ARP=0, TONE=120]
env[ATK=0, DEC=70, SUS=0, REL=30]  fenv=0  mono=1
FX: DIST=5, CHORUS=0, DELAY=20, REVERB=15
MORE: ED_PIT=63 (ENV→PITCH +63 semis)
```
- CHIP=2 (NOISE): ruido de LFSR — el canal de ruido del NES 2A03.
- SWEEP=50: pitch sweep del chip → el "zap" descendente clásico.
- ED_PIT=63: pitch ENV adicional → el disparo baja de tono rápidamente.
- Mono=1: un solo disparo a la vez, sin polifonía.

---

### X-SHOT · Motor: NOISE
**Inspiración:** Disparo de pistola chip — LFSR pitch-tracked.

```
e[MODE=NZ_LFSR, COLOR=0, CUTOFF=127, RES=0, KEYTRK=127, DENSITY=120, DRIFT=0, CRUSH=90]
env[ATK=0, DEC=65, SUS=0, REL=25]  fenv=0  mono=0
FX: DIST=0, CHORUS=0, DELAY=10, REVERB=15
```
- NZ_LFSR: registro de desplazamiento de retroalimentación lineal → ruido periódico pitch-tracked.
- KEYTRK=127: seguimiento de tecla completo → el disparo tiene pitch definido (como NES).
- CRUSH=90: reducción de bits agresiva → sonido 4-bit chip auténtico.
- DENSITY=120: registro LFSR largo → ruido más "sucio" y textured.

---

### X-STATIC · Motor: NOISE
**Inspiración:** Golpe de escudo energético — burst de estática digital.

```
e[MODE=NZ_META, COLOR=0, CUTOFF=95, RES=50, KEYTRK=100, DENSITY=60, DRIFT=20, CRUSH=0]
env[ATK=0, DEC=72, SUS=40, REL=55]  fenv=0  mono=0
FX: DIST=0, CHORUS=15, DELAY=20, REVERB=40
```
- NZ_META: ruido metamórfico — timbre que evoluciona con el DENSITY y DRIFT.
- DRIFT=20: variación temporal del pitch del ruido → textura animada.
- Sustain=40 con Release=55: cola de estática que se apaga gradualmente.
- Reverb 40%: difusión que abre el burst en el espacio → impacto cinematográfico.

---

### X-BOOST · Motor: NOISE
**Inspiración:** Recolección de vida/energía — sonido de power-up ascendente.

```
e[MODE=NZ_ANLG, COLOR=80, CUTOFF=60, RES=50, KEYTRK=90, DENSITY=0, DRIFT=60, CRUSH=0]
env[ATK=0, DEC=85, SUS=0, REL=70]  fenv=0  mono=0
FX: DIST=0, CHORUS=25, DELAY=35, REVERB=55
MORE: ED_PIT=50 (ENV→PITCH +50 semis)
```
- NZ_ANLG: ruido analógico filtrado → textura cálida y natural.
- ED_PIT=50: ENV sube el pitch +50 semis durante el ataque → sweep ascendente de power-up.
- DRIFT=60: fluctuación de pitch agrega movimiento orgánico al sweep.
- Release=70: larga cola que completa el arco sonoro del power-up.

---

### X-COIL · Motor: PHYS
**Inspiración:** Bobina de Tesla / núcleo de Sigma — resonancia metálica sostenida.

```
e[MODEL=PM_MODAL, STRUCT=98, BRIGHT=80, DAMP=100, POS=15, ACC=90, BOW=85, EXCITE=0]
env[ATK=55, DEC=90, SUS=127, REL=90]  fenv=0  mono=0
FX: DIST=0, CHORUS=50, DELAY=20, REVERB=70
```
- PM_MODAL: modelo de resonadores modales (metal, platos) → parciales inarmónicas metálicas.
- BOW=85: excitación de arco virtual → sonido sostenido y continuo.
- BRIGHT=80, DAMP=100: combinación inusual → brillante en ataque, amortiguado en decaimiento.
- Reverb 70%: plato largo convierte el sonido en atmósfera de FX cinematográfico.

> **Nota:** PHYS solo está disponible en pistas pesadas (T1–T4).

---

## Conteo de presets por categoría

| Categoría | Cantidad | Motores usados |
|-----------|----------|----------------|
| X-LEADS | 5 | ANALOG, PHASE, LOFI, TRIO, FM6 |
| X-BASS | 5 | ANALOG(×2), LOFI, TRIO, FM6 |
| X-ARPEGGIO | 5 | ANALOG, PHASE, LOFI, TRIO, PHYS |
| X-PADS | 4 | ANALOG, PHASE, TRIO, FM6 |
| X-DRUMS | 3 | DRUM(×2), DRUM-X |
| X-FX | 7 | ANALOG, PHASE, LOFI, NOISE(×3), PHYS |
| **TOTAL** | **30** | **9 motores** |

---

## Sistema de presets de usuario (slots 1–32)

Los presets X-CORE son **factory presets** (almacenados en ROM del firmware). El usuario puede:
1. Seleccionar cualquier preset X-CORE desde el motor correspondiente.
2. Modificar sus parámetros en tiempo real.
3. Guardar la versión modificada en cualquiera de los 32 slots de usuario (`UP_PUT`).
4. Los slots de usuario se almacenan en flash (sector `0xDC000..0xDFFFF`).

El sistema de presets de usuario (`upreset.c`) es completamente compatible con los presets X-CORE ya que usa la misma estructura `preset_t` serializada mediante el formato UP versión 6.

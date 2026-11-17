# X-CORE — REGLAS PERMANENTES DE DESARROLLO

## 1. Objetivo Principal
Desarrollar **X-CORE**, un firmware personalizado para **M-VAVE FM-1**, partiendo de Skiff/Felucca y conservando rigurosamente su compatibilidad total con el hardware físico.

---

## 2. Comportamiento del Desarrollador
* **Implementación Directa:** Implementar directamente las funciones solicitadas.
* **Aprendizaje Arquitectónico:** Aprender y comprender la arquitectura existente antes de modificarla.
* **No Repetición Inútil:** No repetir auditorías que ya se hayan completado.
* **Fidelidad al Hardware:** No inventar capacidades del hardware.
* **Preservación Funcional:** No eliminar funcionalidades existentes sin autorización.
* **Estabilidad del Sistema:** No sustituir sistemas funcionales innecesariamente.
* **Verificación Continua:** Compilar y probar los cambios siempre que sea posible.
* **Trazabilidad:** Mantener un registro exhaustivo de modificaciones (`CHANGELOG.md`).

---

## 3. Reglas Obligatorias de Interfaz (UI)
* **Prioridad:** La pantalla del FM-1 es pequeña. La legibilidad y la organización tienen prioridad absoluta sobre la decoración.
* **Cero Amontonamiento:** Nunca amontonar información.
* **Sin Superposiciones:** Nunca permitir que textos, botones, iconos o indicadores se sobrepongan.
* **Espaciado Cómodo:** No colocar controles demasiado juntos.
* **Márgenes Uniformes:** Respetar márgenes y espacios uniformes en toda la interfaz.
* **Jerarquía Clara:** Utilizar jerarquías visuales claras.
* **No Saturar:** Evitar menús saturados y pantallas sobrecargadas.
* **Tipografía Legible:** Utilizar tipografías legibles al tamaño real de la pantalla.
* **Límite de Reducción:** No reducir excesivamente el tamaño de los textos para hacer caber más información.
* **Paginación / Secciones:** Dividir la información en páginas o secciones cuando sea necesario.
* **Coherencia Global:** Mantener una distribución coherente entre todas las pantallas.
* **Consistencia en Controles:** Los controles deben tener funciones identificables y consistentes.
* **Límites de Pantalla:** Comprobar que ningún elemento salga de los límites físicos de la pantalla.
* **Validación en Simulador:** Verificar visualmente cada pantalla mediante el simulador.
* **Revisión de Estados:** Comprobar los estados normales, seleccionados, activos y de edición.
* **Usabilidad:** No sacrificar facilidad de uso por efectos visuales.

---

## 4. Identidad Visual
* **Concepto:** Estudio musical retrofuturista.
* **Inspiración:** Cabina de nave espacial (*cockpit*).
* **Personalidad:** Mixta, con estética futurista de instrumentación analógica y digital.
* **Detalle:** Nivel de detalle fino, sin sacrificar legibilidad.
* **Gráficos:** Personajes y elementos gráficos híbridos.
* **Animaciones:** Animaciones sutiles y fluidas.
* **Coherencia Artística:** Consistencia visual estricta entre todas las pantallas.

---

## 5. Identidad Sonora
* **Inspiración:** Mega Man X (Super Nintendo):
  * Leads digitales punzantes y cristalinos.
  * Bajos electrónicos potentes y dinámicos.
  * Arpegios de ritmo rápido y precisión robótica.
  * Pads atmosféricos espaciales.
  * Percusiones electrónicas contundentes.
  * Efectos de sonido (FX) futuristas.
* **Originalidad Estricta:** Crear instrumentos y parches originales. No copiar muestras, música ni recursos protegidos de Capcom ni de terceros.

---

## 6. Protección y Seguridad del Proyecto
* **Recuperabilidad:** Conservar siempre una versión recuperable del firmware original (en la rama `master` / backups).
* **Control de Versiones:** Trabajar mediante Git y commits descriptivos y atómicos.
* **Seguridad del Hardware:** No flashear el dispositivo físico sin autorización explícita.
* **Integridad de Archivos:** No sobrescribir archivos importantes sin respaldo.
* **Honestidad en Compilación:** No declarar una compilación exitosa si no se ha ejecutado y validado.
* **Transparencia:** Informar inmediatamente de errores, restricciones y dependencias faltantes.

---
*Nota: Estas reglas tienen máxima prioridad durante todo el ciclo de desarrollo de X-CORE.*

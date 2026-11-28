# Reporte de QA — Graficador de Funciones (C++17)

**Subagente:** A5 (QA)  
**Archivo evaluado:** `main.cpp` (687 líneas)  
**Resultado global:** **APROBADO CON OBSERVACIONES MENORES** (17/17 casos pasan; 0 errores, 0 avisos, 0 fugas de memoria).

---

## 1. Compilación y sanitizadores

| Verificación | Comando | Resultado |
|---|---|---|
| Compilación estándar | `g++ -std=c++17 -Wall -Wextra -o graficador main.cpp` | Código 0 — **0 errores, 0 avisos** |
| Sanitizadores (compilación) | `g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined -o /tmp/graficador_san main.cpp` | Código 0 — **0 errores, 0 avisos** |
| Sanitizadores (recorrido completo) | Recorrido: cargar ejemplo (7) → ver análisis (2) → graficar una (4) → superpuestas (5) → borrar (8) → cargar ejemplo (7) → superpuestas (5) → salir (0) | Código 0 — **0 fugas de memoria, 0 accesos inválidos, 0 UB** |
| Codificación ASCII | Búsqueda de caracteres no ASCII en `main.cpp` | **Solo ASCII** (sin acentos ni `ñ` en salidas) |
| Fuera de alcance (Sección 2) | Revisión de plantillas, punteros inteligentes, `friend`, STL (`vector`, `map`), sobrecarga de operadores, excepciones | **Cumple** (ningún elemento prohibido presente) |

---

## 2. Verificación de los 4 pilares de la POO

| Pilar | Etiqueta en `main.cpp` | Líneas detectadas | Ejecutado en recorrido normal |
|---|---|---|---|
| Abstracción | `// >>> PILAR 1: ABSTRACCION` | 21, 26, 31, 35, 39 | Sí (contrato `Funcion` usado en todo el programa) |
| Encapsulamiento | `// >>> PILAR 2: ENCAPSULAMIENTO` | 67, 77, 119, 137, 204, 225, 278, 356 | Sí (validación `a != 0`, `A != 0`, `B != 0`, `rango > 0`) |
| Herencia | `// >>> PILAR 3: HERENCIA` | 63, 84, 90, 97, 115, 155, 161, 171, 200, 248, 254, 260 | Sí (`Lineal`, `Cuadratica`, `Seno` derivan de `Funcion`) |
| Polimorfismo | `// >>> PILAR 4: POLIMORFISMO` | 300, 369, 380, 450, 485, 496, 609, 636, 645 | Sí (opción 2, 3, 4, 5 y `liberarRegistro`) |

También están etiquetados los conceptos de apoyo (`// >>> APOYO:`): `constructor`, `validacion de entradas`, `new/delete`, `arreglo` y `estructuras de control`.

---

## 3. Matriz de pruebas (Sección 10 de `PLAN.md`)

| # | Caso | Entrada probada | Resultado esperado | Resultado obtenido | Estado | Causa probable |
|---|---|---|---|---|---|---|
| 1 | Lineal | `m = 2, b = 1; x = 3` (tabla `3..4`, paso `1`) | `7` | `3.00 \| 7.00` | **PASA** | — |
| 2 | Lineal sin raíz | `m = 0, b = 5` (opción 2) | Análisis sin corte con el eje x | `Corte con eje x: No tiene (recta horizontal)` | **PASA** | — |
| 3 | Cuadrática | `a = 1, b = 0, c = -4` (opción 2) | Discriminante 16, raíces −2 y 2, vértice `(0, -4)` | `Discriminante: 16`, `Vertice: (0, -4)`, `Raices reales: x1 = -2, x2 = 2` | **PASA** | — |
| 4 | Cuadrática sin raíces reales | `a = 1, b = 0, c = 4` (opción 2) | Aviso de que no hay raíces reales | `Discriminante: -16`, `Raices reales: No tiene raices reales` | **PASA** | — |
| 5 | Encapsulamiento | `a = 0` al agregar cuadrática | Rechazo con mensaje y nueva petición | `Error: el coeficiente 'a' no puede ser 0...` y vuelve a pedir `a` | **PASA** | — |
| 6 | Seno | `A = 1, B = 1` (opción 2 y tabla en `x = 0`) | Amplitud 1, periodo ≈ 6.28; `f(0) = 0` | `Amplitud: 1`, `Periodo: 6.28`, `0.00 \| 0.00` | **PASA** | — |
| 7 | Seno inválido | `A = 0` y `B = 0` al agregar seno | Rechazo con mensaje | Rechaza `A = 0` y `B = 0` con mensaje y vuelve a pedir | **PASA** | — |
| 8 | Graficar una | Parábola `x^2 - 4`, rango 10 | Curva centrada, vértice en `(0, -4)`, ejes y leyenda | Curva centrada, origen `+`, vértice 4 filas bajo eje x, etiquetas y leyenda `*` | **PASA** | — |
| 9 | Fuera de rango | `5x + 3`, rango 5 | Los puntos que salen del plano se descartan sin error | Plano `[-5, 5]` dibujado sin errores ni desbordes | **PASA** | — |
| 10 | Superpuestas | Opción 7 + opción 5 | Tres símbolos distintos y `X` donde coincidan | Símbolos `*`, `o`, `#`, colisiones `X` y leyenda completa | **PASA** | — |
| 11 | Tabla | Desde `-3` hasta `3`, paso `1` | 7 filas con 2 decimales | 7 filas (`-3.00` a `3.00`) formateadas con 2 decimales | **PASA** | — |
| 12 | Tabla inválida | Paso `0`, `desde > hasta` (`3` a `-3`), `desde == hasta` (`2` a `2`) | Rechazo con mensaje | Mensajes de error claros en los tres casos | **PASA** | — |
| 13 | Escala inválida | Rango `0` y `-5` (opción 6) | Rechazo con mensaje | `Error: el rango del plano debe ser mayor que 0.` en ambos | **PASA** | — |
| 14 | Registro lleno | Opción 7 (3 funciones) + opción 1 | Aviso de que no hay espacio | `Aviso: el registro esta lleno (maximo 3 funciones).` | **PASA** | — |
| 15 | Lista vacía | Opciones 2, 3, 4 y 5 sin funciones | Aviso y regreso al menú | `Aviso: no hay funciones registradas.` en las 4 opciones | **PASA** | — |
| 16 | Entrada inválida | `"abc"` en menú y en coeficientes `m` y `b` | No se rompe; se vuelve a pedir | `Entrada invalida...` y continúa normalmente hasta registrar `2x + 1` | **PASA** | — |
| 17 | Memoria | Cargar ejemplo, graficar, borrar, cargar y salir con ASan/UBSan | Sin fugas ni accesos inválidos | Código 0, sin errores de ASan/UBSan ni fugas | **PASA** | — |

---

## 4. Lista de hallazgos

No se encontraron errores bloqueantes ni fallos en la matriz de pruebas. Se registran 3 observaciones menores (no bloqueantes) para decisión del techlead:

1. **[Menor] Extensión de `main.cpp` por encima del rango orientativo (687 líneas vs. 300–420 líneas de la sección 2).**
   - **Subagentes responsables:** A2 (`borradores/a2_derivadas.cpp`), A3 (`borradores/a3_graficador.cpp`) y A4 (`borradores/a4_interfaz.cpp`).
   - **Causa probable:** Comentarios explicativos extensos y espaciado vertical amplio en las secciones S3–S6. No afecta funcionalidad ni compilación; solo requiere ajuste si el techlead exige estrictamente el tope de 420 líneas.

2. **[Menor] Etiquetas de extremos del eje x truncadas a entero en `Graficador::imprimirLienzo` (`main.cpp:337-339`).**
   - **Subagente responsable:** A3 (`borradores/a3_graficador.cpp`).
   - **Causa probable:** Uso de `static_cast<int>(rango)` al imprimir `x=-rango` y `x=rango`. Con los rangos sugeridos (`5`, `10`, `20`) es exacto, pero con un rango decimal pequeño como `0.5` imprimiría `x=0` en ambos extremos.

3. **[Menor] Caso borde `m = 0, b = 0` en `Lineal::mostrarAnalisis` (`main.cpp:101-109`).**
   - **Subagente responsable:** A2 (`borradores/a2_derivadas.cpp`).
   - **Causa probable:** Cuando `m == 0` asume recta horizontal sin corte con el eje x; para `b == 0` (`f(x) = 0`) la recta coincide con todo el eje x. El caso 2 de la matriz (`m = 0, b = 5`) pasa sin problemas.

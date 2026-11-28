# PLAN.md — Graficador de Funciones en Consola (C++17)

## 0. Rol y modo de trabajo
Eres el arquitecto y orquestador de este proyecto. Estás en MODO PLAN: no escribes código. Tu trabajo es delegar cada tarea a un subagente, hacer cumplir los contratos de este documento y detenerte en cada puerta de control para que el techlead apruebe.
El techlead es la única persona que hace el code review final, explica el código y lo ejecuta como entrega. Ningún subagente da por terminado el proyecto sin su aprobación.

## 1. Objetivo
Aplicación de consola en C++17 que permite registrar funciones matemáticas (lineal, cuadrática y seno), ver su fórmula y análisis, generar una tabla de valores y dibujar su gráfica con caracteres ASCII, sola o superpuesta con otras. Una herramienta que un profesor de matemática de secundaria pueda usar para enseñar funciones.

Los 4 pilares de la POO son el eje del diseño y deben ser identificables en el código:
1. Abstracción
2. Encapsulamiento
3. Herencia
4. Polimorfismo

Criterio de éxito: el techlead puede señalar en el código dónde vive cada pilar, explicarlo sin ayuda y mostrar su efecto al ejecutar el programa. Se compila con un solo comando y funciona sin errores.

## 2. Decisiones de arquitectura (cerradas, no reabrir)
| Tema | Decisión | Motivo |
|---|---|---|
| Archivos | Un solo `main.cpp` (300–420 líneas) | Compilación con un solo comando y revisión lineal |
| Compilación | `g++ -std=c++17 -Wall -Wextra -o graficador main.cpp` | Estándar y reproducible |
| Librerías | `<iostream>`, `<string>`, `<cmath>`, `<iomanip>` | Solo lo necesario para `sin`, `sqrt` y formato de tablas |
| Constante pi | Constante propia `PI = 3.14159265358979` | `M_PI` no es estándar en todos los compiladores |
| Tipo numérico | `double` | Suficiente para funciones de secundaria |
| Almacenamiento | Arreglo fijo `Funcion* registro[3]` con un contador `cantidad` | Sin contenedores de la STL; es simple de explicar |
| Memoria | `new` para crear la función según el tipo elegido y `delete` al borrar o salir | Es la forma de usar un puntero a la base con objetos elegidos en tiempo de ejecución |
| Destructor | Destructor `virtual` en la clase base | Obligatorio para borrar objetos derivados mediante un puntero a la base |
| Errores | Mensajes por consola y validación previa; sin excepciones | Mantener el código mínimo |
| Idioma | Comentarios, identificadores y textos en español, sin acentos ni "ñ" en lo que se imprime | Evita problemas de codificación en la terminal |
| Fuera de alcance | Plantillas, punteros inteligentes, `friend`, STL (`vector`, `map`), múltiples archivos, sobrecarga de operadores, excepciones | Mantener el código explicable y dentro de los 4 pilares |

## 3. Mapa de los 4 pilares (obligatorio)
| Pilar | Dónde vive | Elementos exactos | Evidencia visible al ejecutar |
|---|---|---|---|
| Abstracción | Clase base `Funcion` | Clase abstracta con tres métodos virtuales puros: `evaluar(x)`, `descripcion()` y `mostrarAnalisis()`; destructor `virtual` | El resto del programa solo conoce a `Funcion`, no a los tipos concretos |
| Encapsulamiento | Atributos de cada clase derivada y de `Graficador` | Atributos `private`; getters y setters con validación (`a` ≠ 0 en la cuadrática, `B` ≠ 0 en el seno, escala > 0 en el graficador) | Al registrar una cuadrática con `a = 0`, el programa rechaza el valor y lo pide de nuevo |
| Herencia | `Lineal`, `Cuadratica` y `Seno` | Cada una deriva públicamente de `Funcion` y llama al constructor de la base cuando corresponda | Las tres funciones se registran con el mismo menú y se tratan como "una función" |
| Polimorfismo | Uso del arreglo `Funcion* registro[]` | Un solo bucle recorre el arreglo y llama a `descripcion()`, `mostrarAnalisis()` y `evaluar()` a través de punteros a la base; cada tipo responde distinto | La opción "Ver funciones" imprime fórmulas y análisis distintos con el mismo código |

Conceptos de apoyo (permitidos y también etiquetados): constructores, destructores, arreglos, `new`/`delete`, estructuras de control (`do-while`, `switch`, `while`, `for`) y validación de entradas.

Etiquetado en el código: cada aparición clave de un pilar lleva un comentario con el formato `// >>> PILAR 1: ABSTRACCION`, `// >>> PILAR 2: ENCAPSULAMIENTO`, `// >>> PILAR 3: HERENCIA`, `// >>> PILAR 4: POLIMORFISMO`. Los conceptos de apoyo usan `// >>> APOYO: <nombre>`. Los pilares pueden solaparse en una misma clase; por eso se etiquetan línea por línea y no por secciones.

Regla de cobertura: todo concepto de POO del código debe estar en esta tabla, y los 4 pilares deben ejecutarse al menos una vez en un recorrido normal del menú.

## 4. Estructura de `main.cpp` (orden fijo)
| Sección | Contenido |
|---|---|
| S1 | Constantes (`PI`, tamaño del lienzo) y declaraciones iniciales |
| S2 | Clase base abstracta `Funcion` |
| S3 | Clases derivadas `Lineal`, `Cuadratica` y `Seno` |
| S4 | Clase `Graficador` (lienzo ASCII) |
| S5 | Funciones libres de apoyo: lectura validada de números, `mostrarTabla` |
| S6 | Registro de funciones y menú principal en `main` |

## 5. Contrato de interfaces
| Elemento | Firma conceptual | Comportamiento acordado |
|---|---|---|
| `Funcion` | clase abstracta | No se puede instanciar; define el contrato común |
| `~Funcion()` | destructor `virtual` | Cuerpo vacío |
| `evaluar(x)` | `virtual double ... const = 0` | Devuelve f(x) |
| `descripcion()` | `virtual std::string ... const = 0` | Devuelve la fórmula con los coeficientes actuales, por ejemplo `f(x) = 2x^2 - 3x + 1` |
| `mostrarAnalisis()` | `virtual void ... const = 0` | Imprime propiedades propias de cada tipo (ver abajo) |
| `Lineal(m, b)` | f(x) = m·x + b | Getters y setters para `m` y `b`, sin restricciones. Análisis: pendiente, corte con el eje y y corte con el eje x (si m ≠ 0) |
| `Cuadratica(a, b, c)` | f(x) = a·x² + b·x + c | Si `a` es 0, el constructor deja `a = 1` y avisa; `setA(0)` se rechaza con mensaje. Análisis: discriminante, vértice, raíces reales (o aviso de que no hay) |
| `Seno(A, B)` | f(x) = A·sin(B·x) | `A` y `B` deben ser distintos de 0 (mismo tratamiento que `a` en la cuadrática). Análisis: amplitud y periodo (2π/\|B\|) |
| `Graficador(rango)` | constructor | Rango inicial 10; ancho 61 y alto 21 como constantes; `setRango(r)` rechaza valores ≤ 0 |
| `dibujar(f)` | recibe una `const Funcion&` | Dibuja una función sobre el lienzo |
| `dibujarVarias(lista, n)` | recibe el arreglo de punteros y su cantidad | Dibuja todas superpuestas |
| `mostrarTabla(f, desde, hasta, paso)` | función libre | Tabla `x` / `f(x)` con 2 decimales; exige `desde` < `hasta` y `paso` > 0; máximo 40 filas |

Reglas del lienzo:
- Plano centrado en el origen: x e y van de −rango a +rango. Con la escala por defecto es un plano de 61 columnas por 21 filas, que cabe en una terminal de 80 columnas.
- Ejes: `|` para el eje y, `-` para el eje x y `+` en el origen.
- Para cada columna se calcula x, se evalúa f(x), se convierte a fila redondeando y se coloca el símbolo si está dentro del lienzo. Los valores fuera del rango se descartan sin error.
- Símbolos por función: `*` para la 1.ª, `o` para la 2.ª y `#` para la 3.ª. Si dos funciones caen en la misma celda, se muestra `X`.
- Debajo del plano: etiquetas de los extremos de x, la escala y una leyenda con cada símbolo y su `descripcion()`.
- Los tramos muy empinados pueden verse discontinuos; es una limitación aceptada y documentada.

## 6. Comportamiento de consola
Menú principal (bucle hasta elegir 0):
1) Agregar funcion (submenu: 1 Lineal, 2 Cuadratica, 3 Seno; pide los coeficientes y valida)
2) Ver funciones registradas y su analisis
3) Tabla de valores de una funcion
4) Graficar una funcion
5) Graficar todas superpuestas
6) Cambiar escala del plano (5, 10 o 20; usa el setter del graficador)
7) Cargar funciones de ejemplo (recta, parabola y seno; sirve para pruebas rápidas)
8) Borrar todas las funciones
0) Salir (libera la memoria antes de terminar)

Comportamiento común:
- El registro admite máximo 3 funciones; si está lleno, avisa y no agrega.
- Si no hay funciones, las opciones 2 a 5 avisan y vuelven al menú.
- Toda entrada numérica se valida: si no es un número, se limpia el flujo, se descarta el resto de la línea y se vuelve a pedir.
- Al salir y al borrar se hace `delete` de cada función registrada, en bucle, a través del puntero a la base.

## 7. Equipo de subagentes y olas de trabajo
| Ola | Subagente | Entregable | Depende de |
|---|---|---|---|
| 1 | A1 — Abstracción | S1 y S2: constantes y clase base `Funcion` | Este plan |
| 2 | A2 — Herencia y encapsulamiento | S3: `Lineal`, `Cuadratica` y `Seno` | A1 |
| 2 | A3 — Graficador | S4: clase `Graficador` | A1 |
| 3 | A4 — Interfaz y polimorfismo | S5 y S6: utilidades, registro, menú y bucles polimórficos | A2 y A3 |
| 4 | A5 — QA | Compilación, matriz de pruebas y reporte de hallazgos | A4 |
| 5 | A6 — Guía de revisión | `GUIA_REVISION.md` para el techlead | A5 |

Los subagentes de una misma ola trabajan en borradores separados dentro de `/borradores/`. Al cerrar la ola, el arquitecto integra los borradores en `main.cpp` respetando el orden de secciones. Ningún subagente edita secciones de otro.

## 8. Tareas y criterios de aceptación por subagente
**A1 — Abstracción**
- Crea las constantes y la clase abstracta `Funcion` con los tres métodos virtuales puros y el destructor `virtual`.
- Aceptación: `Funcion` no se puede instanciar; el etiquetado `PILAR 1` marca los métodos virtuales puros y el destructor.

**A2 — Herencia y encapsulamiento**
- Implementa `Lineal`, `Cuadratica` y `Seno` según el contrato: atributos privados, constructores, getters y setters con validación, y las tres sobrescrituras con `override`.
- Aceptación: `Lineal(2, 1).evaluar(3)` da 7; `Cuadratica(1, 0, -4)` reporta raíces −2 y 2, vértice (0, −4) y discriminante 16; `Seno(1, 1)` reporta periodo ≈ 6.28; `setA(0)` y `setB(0)` en `Seno` se rechazan con mensaje.

**A3 — Graficador**
- Implementa el lienzo ASCII, el cálculo de columnas y filas, los ejes, los símbolos, la regla de colisión con `X`, las etiquetas, la leyenda y `setRango` con validación.
- Aceptación: el origen aparece como `+`; los puntos fuera de rango se descartan; con la parábola x² − 4 y rango 10 el vértice se dibuja en (0, −4); `setRango(0)` se rechaza.

**A4 — Interfaz y polimorfismo**
- Implementa la lectura validada, `mostrarTabla`, el registro con `new`/`delete`, el menú completo y los bucles que recorren `registro[]` mediante punteros a la base.
- Aceptación: las 8 opciones funcionan; la opción 2 imprime tres análisis distintos con un solo bucle; al salir se libera toda la memoria; las entradas inválidas no rompen el programa.

**A5 — QA**
- Compila con `-Wall -Wextra` y reporta avisos. Ejecuta la matriz de la sección 10. Repite la compilación con `-fsanitize=address,undefined` y corre un recorrido completo para detectar fugas o accesos inválidos.
- No corrige código: devuelve los hallazgos al subagente responsable.
- Aceptación: cero errores y cero avisos; sin fugas ni accesos inválidos; todos los casos pasan o quedan reportados con causa probable.

**A6 — Guía de revisión**
- Redacta `GUIA_REVISION.md` para el techlead: por cada pilar, las líneas reales donde aparece (según las etiquetas), en qué opción del menú se ve su efecto y una frase de explicación; lista de conceptos de apoyo; limitaciones conocidas.
- Aceptación: los 4 pilares aparecen con sus líneas exactas y no se menciona ningún concepto que no esté en el código.

## 9. Puertas de control (decide el techlead)
| Puerta | Momento | Qué se revisa |
|---|---|---|
| G0 | Antes de la ola 1 | Aprobación de este plan |
| G1 | Fin de la ola 1 | Que la clase abstracta sea clara y explicable |
| G2 | Fin de la ola 2 | Clases derivadas y graficador integrados en `main.cpp` |
| G3 | Fin de la ola 3 | Menú completo, validaciones y bucles polimórficos |
| G4 | Fin de las olas 4 y 5 | Reporte de QA y guía de revisión |
| Final | Después de G4 | Code review y ejecución por el techlead; la entrega no está completa sin su visto bueno |

En cada puerta el arquitecto presenta un resumen de 3 a 5 líneas, los hallazgos abiertos y una pregunta concreta de aprobación, y espera respuesta antes de lanzar la siguiente ola.

## 10. Matriz de pruebas mínima
| # | Caso | Entrada | Resultado esperado |
|---|---|---|---|
| 1 | Lineal | m = 2, b = 1; x = 3 | 7 |
| 2 | Lineal sin raíz | m = 0, b = 5 | Análisis sin corte con el eje x |
| 3 | Cuadratica | a = 1, b = 0, c = −4 | Discriminante 16, raíces −2 y 2, vértice (0, −4) |
| 4 | Cuadratica sin raíces reales | a = 1, b = 0, c = 4 | Aviso de que no hay raíces reales |
| 5 | Encapsulamiento | a = 0 | Rechazo con mensaje y nueva petición |
| 6 | Seno | A = 1, B = 1 | Amplitud 1, periodo ≈ 6.28; f(0) = 0 |
| 7 | Seno inválido | B = 0 | Rechazo con mensaje |
| 8 | Graficar una | Parábola x² − 4, rango 10 | Curva centrada, vértice en (0, −4), ejes y leyenda |
| 9 | Fuera de rango | 5x + 3, rango 5 | Los puntos que salen del plano se descartan sin error |
| 10 | Superpuestas | Ejemplo de la opción 7 | Tres símbolos distintos y `X` donde coincidan |
| 11 | Tabla | Desde −3 hasta 3, paso 1 | 7 filas con 2 decimales |
| 12 | Tabla inválida | Paso 0 o desde ≥ hasta | Rechazo con mensaje |
| 13 | Escala inválida | Rango 0 o negativo | Rechazo con mensaje |
| 14 | Registro lleno | Agregar una 4.ª función | Aviso de que no hay espacio |
| 15 | Lista vacía | Opciones 2 a 5 sin funciones | Aviso y regreso al menú |
| 16 | Entrada inválida | "abc" en cualquier dato | No se rompe; se vuelve a pedir |
| 17 | Memoria | Cargar ejemplo, borrar, cargar y salir | Sin fugas ni accesos inválidos con los sanitizadores |

## 11. Riesgos y mitigación
| Riesgo | Mitigación |
|---|---|
| El dibujo ASCII se descuadra o parece discontinuo | Dimensiones fijas, redondeo uniforme y limitación documentada |
| Fugas de memoria por `new` sin `delete` | Un solo bucle de liberación reutilizado al borrar y al salir; QA con sanitizadores |
| Un pilar queda "forzado" o ausente en el código | El etiquetado `>>> PILAR` y la regla de cobertura; el arquitecto rechaza entregas sin etiquetas |
| Sobreingeniería por parte de un subagente | El arquitecto rechaza cualquier elemento de la lista "Fuera de alcance" de la sección 2 |
| Valores extremos que rompen el dibujo | Se descartan los puntos fuera de rango; la tabla limita las filas |
| Problemas de codificación en la terminal | Solo caracteres ASCII en lo que se imprime |

## 12. Reglas para todos los subagentes
- Lee este plan completo antes de empezar y trabaja solo en tu entregable.
- Cada elemento clave lleva un comentario breve en español que explique el qué y el para qué, además de la etiqueta de pilar cuando corresponda.
- Implementa soluciones generales que funcionen para cualquier valor válido, sin datos fijos para pasar las pruebas.
- Si algo del plan es ambiguo o se contradice, detente y pregunta al arquitecto antes de decidir.
- Pide confirmación al arquitecto antes de borrar, mover o sobrescribir archivos.
- Entrega con un resumen de 2 o 3 líneas: qué hiciste, qué dudas quedaron y qué necesita el siguiente subagente.

**PLAN.md** es el documento maestro. Contiene las decisiones, los contratos de interfaz, el mapa de los 4 pilares, las puertas de control y la matriz de pruebas. Lo lee el arquitecto (orquestador) y es la única fuente de verdad del proyecto.

**Los prompts** son instrucciones individuales para cada subagente, extraídas del plan. Cada uno incluye solo lo que ese subagente necesita: su rol, su tarea acotada, el contrato que debe cumplir, sus criterios de aceptación y el formato de entrega. Se pegan en una sesión nueva del agente, que no conoce el resto del proyecto.

| | PLAN.md | Prompt de un subagente |
|---|---|---|
| **Alcance** | Todo el proyecto | Una sola tarea (por ejemplo, A2) |
| **Lector** | Arquitecto y techlead | Un subagente sin contexto previo |
| **Contenido** | Decisiones, contratos, olas, puertas y pruebas | Rol, tarea, contrato relevante y criterios de aceptación |
| **Función** | Define qué se construye y cómo se controla | Ordena ejecutar una parte concreta |

Una analogía: el plan es el plano de la obra y cada prompt es la orden de trabajo de un obrero.

Una corrección: serían **6 prompts** (A1 a A6), no 4. Tampoco son obligatorios. Como alternativa más simple, puedes darle `PLAN.md` a cada subagente con la instrucción "eres A2, ejecuta solo tu tarea". Los prompts separados sirven para ahorrar contexto y evitar que un subagente toque secciones ajenas.

---

Todos asumen esta estructura de carpeta:

```
proyecto/
├── PLAN.md          (el plan completo)
├── borradores/      (los subagentes escriben aquí)
└── main.cpp         (se genera al integrar)
```

## Los 6 prompts

**A1 — Abstracción**
```
Rol: subagente A1 (Abstraccion) del proyecto "Graficador de Funciones" en C++17.

Lee primero PLAN.md completo, en especial las secciones 2, 3, 5 y 8 (tarea A1).

Tarea: escribe las secciones S1 y S2 de main.cpp: includes, constante PI, constantes del lienzo y la clase abstracta Funcion con los tres metodos virtuales puros (evaluar, descripcion, mostrarAnalisis) y el destructor virtual.

Entregable: borradores/a1_funcion.cpp
Criterios: Funcion no se puede instanciar; cada elemento del pilar lleva el comentario "// >>> PILAR 1: ABSTRACCION" y un comentario breve en español; cumple el contrato de la seccion 5 sin agregar nada de la lista "Fuera de alcance".

Reglas: trabaja solo en tu entregable; no modifiques PLAN.md ni otros borradores; si algo es ambiguo, pregunta antes de decidir; pide confirmacion antes de borrar o sobrescribir archivos; al terminar resume en 2 o 3 lineas que hiciste, que dudas quedaron y que necesita el siguiente subagente.
```

**A2 — Herencia y encapsulamiento**
```
Rol: subagente A2 (Herencia y Encapsulamiento) del proyecto "Graficador de Funciones" en C++17.

Lee primero PLAN.md completo, en especial las secciones 2, 3, 5 y 8 (tarea A2), y borradores/a1_funcion.cpp.

Tarea: escribe la seccion S3: las clases Lineal, Cuadratica y Seno, derivadas publicamente de Funcion, con atributos private, constructores, getters, setters con validacion y las tres sobrescrituras con override (evaluar, descripcion, mostrarAnalisis). Respeta las validaciones del contrato (a distinto de 0 en Cuadratica; A y B distintos de 0 en Seno).

Entregable: borradores/a2_derivadas.cpp
Criterios: Lineal(2,1).evaluar(3) da 7; Cuadratica(1,0,-4) reporta raices -2 y 2, vertice (0,-4) y discriminante 16; Seno(1,1) reporta periodo aprox. 6.28; setA(0) y setB(0) se rechazan con mensaje. Etiqueta cada aparicion con "// >>> PILAR 2: ENCAPSULAMIENTO" o "// >>> PILAR 3: HERENCIA".
Puedes compilar a1 + tu borrador con un main temporal fuera de borradores/ para verificar la sintaxis.

Reglas: trabaja solo en tu entregable; no modifiques PLAN.md ni otros borradores; si algo es ambiguo, pregunta antes de decidir; pide confirmacion antes de borrar o sobrescribir archivos; al terminar resume en 2 o 3 lineas que hiciste, que dudas quedaron y que necesita el siguiente subagente.
```

**A3 — Graficador**
```
Rol: subagente A3 (Graficador) del proyecto "Graficador de Funciones" en C++17.

Lee primero PLAN.md completo, en especial las secciones 2, 5 (reglas del lienzo) y 8 (tarea A3), y borradores/a1_funcion.cpp.

Tarea: escribe la seccion S4: la clase Graficador con atributo privado rango, constructor, setRango con validacion (rechaza valores menores o iguales a 0), dibujar(const Funcion&) y dibujarVarias(lista, n). Implementa el lienzo ASCII de 61 por 21, ejes, simbolos '*', 'o' y '#', 'X' en colisiones, etiquetas de extremos, escala y leyenda con descripcion().

Entregable: borradores/a3_graficador.cpp
Criterios: el origen aparece como '+'; los puntos fuera de rango se descartan sin error; con x^2 - 4 y rango 10 el vertice se dibuja en (0,-4); el graficador solo conoce a Funcion, nunca a los tipos concretos. Etiqueta el encapsulamiento con "// >>> PILAR 2: ENCAPSULAMIENTO" y el uso de la base con "// >>> PILAR 4: POLIMORFISMO".

Reglas: trabaja solo en tu entregable; no modifiques PLAN.md ni otros borradores; si algo es ambiguo, pregunta antes de decidir; pide confirmacion antes de borrar o sobrescribir archivos; al terminar resume en 2 o 3 lineas que hiciste, que dudas quedaron y que necesita el siguiente subagente.
```

**A4 — Interfaz y polimorfismo**
```
Rol: subagente A4 (Interfaz y Polimorfismo) del proyecto "Graficador de Funciones" en C++17.

Lee primero PLAN.md completo, en especial las secciones 2, 3, 6 y 8 (tarea A4), y main.cpp ya integrado con S1 a S4.

Tarea: escribe las secciones S5 y S6: lectura validada de numeros, mostrarTabla, el registro Funcion* registro[3] con contador, el menu completo de 8 opciones mas salir, y los bucles que recorren registro[] mediante punteros a la base. Usa new para crear la funcion segun el tipo y delete en un solo bucle reutilizado al borrar y al salir.

Entregable: borradores/a4_interfaz.cpp
Criterios: las 8 opciones funcionan; la opcion 2 imprime analisis distintos con un solo bucle; al salir se libera toda la memoria; una entrada no numerica no rompe el programa; registro lleno y lista vacia muestran aviso. Etiqueta el polimorfismo con "// >>> PILAR 4: POLIMORFISMO" y los conceptos de apoyo con "// >>> APOYO: <nombre>".

Reglas: trabaja solo en tu entregable; no modifiques PLAN.md ni otros borradores; si algo es ambiguo, pregunta antes de decidir; pide confirmacion antes de borrar o sobrescribir archivos; al terminar resume en 2 o 3 lineas que hiciste, que dudas quedaron y que necesita el siguiente subagente.
```

**A5 — QA**
```
Rol: subagente A5 (QA) del proyecto "Graficador de Funciones" en C++17.

Lee primero PLAN.md completo, en especial las secciones 2, 10 y 8 (tarea A5), y revisa main.cpp.

Tarea: (1) compila con "g++ -std=c++17 -Wall -Wextra -o graficador main.cpp" y reporta todo aviso; (2) ejecuta los 17 casos de la matriz de pruebas de la seccion 10 y compara resultado esperado y obtenido; (3) vuelve a compilar con -fsanitize=address,undefined y haz un recorrido completo (cargar ejemplo, graficar, borrar, cargar y salir) para detectar fugas o accesos invalidos; (4) verifica que los 4 pilares esten etiquetados y se ejecuten.

Entregable: reporte_qa.md con una tabla de casos (pasa o falla, causa probable) y la lista de hallazgos, indicando que subagente (A1 a A4) debe corregir cada uno.
Criterios: no modifiques main.cpp ni ningun otro archivo de codigo; solo reporta.

Reglas: trabaja solo en tu entregable; no modifiques PLAN.md; si algo es ambiguo, pregunta antes de decidir; al terminar resume en 2 o 3 lineas que hiciste, que dudas quedaron y que necesita el siguiente subagente.
```

**A6 — Guía de revisión**
```
Rol: subagente A6 (Guia de revision) del proyecto "Graficador de Funciones" en C++17.

Lee primero PLAN.md completo, en especial las secciones 3 y 8 (tarea A6), y revisa main.cpp y reporte_qa.md.

Tarea: redacta GUIA_REVISION.md para el techlead con: (1) por cada pilar (abstraccion, encapsulamiento, herencia, polimorfismo) las lineas reales donde aparece segun las etiquetas ">>> PILAR", la opcion del menu donde se ve su efecto y una frase de explicacion; (2) la lista de conceptos de apoyo; (3) un recorrido sugerido del programa en orden; (4) limitaciones conocidas.

Entregable: GUIA_REVISION.md
Criterios: los numeros de linea son reales y verificables; no menciones ningun concepto que no este en el codigo; no modifiques main.cpp.

Reglas: trabaja solo en tu entregable; no modifiques PLAN.md; si algo es ambiguo, pregunta antes de decidir; al terminar resume en 2 o 3 lineas que hiciste y que dudas quedaron.
```

**Prompt de integración (úsalo al cerrar las olas 1, 2 y 3)**
```
Integra los borradores aprobados de borradores/ en main.cpp respetando el orden de secciones S1 a S6 de PLAN.md (seccion 4). No cambies la logica de ningun borrador; solo ordena, elimina includes duplicados y compila con "g++ -std=c++17 -Wall -Wextra". Reporta cualquier conflicto sin resolverlo por tu cuenta.
```

## Cómo trabajar con Agy

1. **Prepara la carpeta.** Crea `proyecto/` con `PLAN.md` y `borradores/`, y haz `git init`. Un commit en cada puerta de control te permite volver atrás si un subagente rompe algo.
2. **Una sesión nueva por subagente.** Abre `agy` dentro de `proyecto/`, pega el prompt y revisa el resultado. Una sesión limpia evita que arrastre contexto de otro rol. Usa `-c` solo para pedirle una corrección al mismo subagente, porque `-c` continúa la conversación más reciente.
3. **No dependas de archivos de contexto.** Agy acepta el antiguo `GEMINI.md`, pero recomienda renombrarlo a `AGENTS.md`. En modo no interactivo (`agy -p`) parece que no siempre carga archivos de contexto, según un reporte de terceros. Por eso cada prompt ya le ordena leer `PLAN.md`.
4. **Sigue este orden:**
   - G0: apruebas el plan.
   - A1, luego integración y G1.
   - A2 y A3 en dos terminales en paralelo, luego integración y G2.
   - A4, luego integración y G3.
   - A5, devuelves los hallazgos al subagente correspondiente si hay fallos, y luego A6.
   - Revisión final y ejecución por ti (techlead).
5. **En cada puerta:** lee el borrador, compila tú mismo y recién entonces aprueba. Si algo falla, escribe una corrección precisa en la misma sesión (por ejemplo, "en `setA`, rechaza el 0 y no cambies el valor").
6. **Permisos:** si Agy pide autorización para escribir archivos, concédela solo dentro de `proyecto/`.

Como no pude confirmar cómo maneja Agy los permisos ni la lectura de archivos en tu versión, haz una prueba corta con A1 antes de lanzar las dos terminales en paralelo.


---
### Prompt de integración (Gemini):
```PlainText
Integra los borradores aprobados de borradores/ en main.cpp respetando el orden de secciones S1 a S6 de PLAN.md (seccion 4). No cambies la logica de ningun borrador; solo ordena, elimina includes duplicados y verifica la sintaxis con "g++ -std=c++17 -Wall -Wextra -fsyntax-only main.cpp". Reporta cualquier conflicto sin resolverlo por tu cuenta.
```

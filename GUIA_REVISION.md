# Guía de Revisión para el Techlead — Graficador de Funciones (C++17)

**Archivo fuente:** `main.cpp` (687 líneas, secciones S1 a S6)  
**Compilación:** `g++ -std=c++17 -Wall -Wextra -o graficador main.cpp`  
**Ejecución:** `./graficador`

---

## 1. Mapa de los 4 pilares de la POO en `main.cpp`

### Pilar 1: Abstracción (`// >>> PILAR 1: ABSTRACCION`)
- **Líneas reales en `main.cpp`:**
  - **Líneas 21–42:** Clase base abstracta `Funcion`.
  - **Líneas 26–29:** Destructor virtual `virtual ~Funcion() {}`.
  - **Líneas 31–33:** Método virtual puro `virtual double evaluar(double x) const = 0;`.
  - **Líneas 35–37:** Método virtual puro `virtual std::string descripcion() const = 0;`.
  - **Líneas 39–41:** Método virtual puro `virtual void mostrarAnalisis() const = 0;`.
- **Dónde se ve su efecto en el menú:** En todo el programa (especialmente opciones **2, 3, 4 y 5**), porque tanto `Graficador` como `mostrarTabla` y el arreglo `Funcion* registro[3]` trabajan únicamente contra el contrato de `Funcion` sin conocer los tipos concretos.
- **Frase de explicación:** `Funcion` define qué debe saber hacer cualquier función matemática (`evaluar`, `descripcion`, `mostrarAnalisis`) sin poder instanciarse directamente, obligando a las clases derivadas a implementar ese contrato.

---

### Pilar 2: Encapsulamiento (`// >>> PILAR 2: ENCAPSULAMIENTO`)
- **Líneas reales en `main.cpp`:**
  - **`Lineal`:** atributos `private` `m` y `b` (**líneas 67–70**); getters y setters (**líneas 77–82**).
  - **`Cuadratica`:** atributos `private` `a`, `b`, `c` (**líneas 119–123**); getters y `setA` con validación `a != 0` (**líneas 137–153**).
  - **`Seno`:** atributos `private` `A`, `B` (**líneas 204–207**); getters y `setA`/`setB` con validación `A != 0` y `B != 0` (**líneas 225–246**).
  - **`Graficador`:** atributo `private` `rango` (**líneas 278–280**); `getRango` y `setRango` con validación `rango > 0` (**líneas 356–367**).
- **Dónde se ve su efecto en el menú:**
  - **Opción 1 (Agregar función):** al elegir Cuadrática con `a = 0` o Seno con `A = 0` o `B = 0`, el setter rechaza el valor con mensaje de error y vuelve a pedirlo.
  - **Opción 6 (Cambiar escala):** al ingresar `0` o un valor negativo, `Graficador::setRango` rechaza el cambio.
- **Frase de explicación:** Los datos internos de cada clase son `private` y solo se modifican mediante setters que protegen las invariantes matemáticas (`a != 0`, `A != 0`, `B != 0` y `rango > 0`).

---

### Pilar 3: Herencia (`// >>> PILAR 3: HERENCIA`)
- **Líneas reales en `main.cpp`:**
  - **`Lineal : public Funcion`:** declaración (**líneas 63–65**) y sobrescrituras `override` de `evaluar` (**84–88**), `descripcion` (**90–95**) y `mostrarAnalisis` (**97–112**).
  - **`Cuadratica : public Funcion`:** declaración (**líneas 115–117**) y sobrescrituras `override` de `evaluar` (**155–159**), `descripcion` (**161–169**) y `mostrarAnalisis` (**171–197**).
  - **`Seno : public Funcion`:** declaración (**líneas 200–202**) y sobrescrituras `override` de `evaluar` (**248–252**), `descripcion` (**254–258**) y `mostrarAnalisis` (**260–269**).
- **Dónde se ve su efecto en el menú:** **Opción 1 (Agregar función)** y **Opción 7 (Cargar funciones de ejemplo)**, donde los tres tipos concretos se guardan en el mismo arreglo `Funcion* registro[3]` porque todos son una `Funcion`.
- **Frase de explicación:** `Lineal`, `Cuadratica` y `Seno` heredan públicamente de `Funcion` y especializan su comportamiento sobrescribiendo con `override` los tres métodos del contrato base.

---

### Pilar 4: Polimorfismo (`// >>> PILAR 4: POLIMORFISMO`)
- **Líneas reales en `main.cpp`:**
  - **`Graficador::trazarFuncion` (líneas 300–327):** evalúa `f.evaluar(x)` a través de `const Funcion&`.
  - **`Graficador::dibujar` (líneas 369–378):** dibuja una función mediante `const Funcion&` y llama a `f.descripcion()`.
  - **`Graficador::dibujarVarias` (líneas 380–407):** recorre `Funcion* const lista[]` e invoca `evaluar` y `descripcion` sobre cada puntero base.
  - **`mostrarTabla` (líneas 450–482):** genera la tabla `x / f(x)` recibiendo `const Funcion&`.
  - **`liberarRegistro` (líneas 484–494):** ejecuta `delete registro[i]` a través de `Funcion*`, invocando el destructor virtual.
  - **`elegirFuncion` (líneas 496–512):** lista las funciones llamando a `registro[i]->descripcion()`.
  - **Opción 2 en `main` (líneas 609–616):** un único bucle `for` recorre `registro[]` llamando a `registro[i]->descripcion()` y `registro[i]->mostrarAnalisis()`.
  - **Opciones 4 y 5 en `main` (líneas 636–638 y 645–647):** invocan `graficador.dibujar(*registro[idx])` y `graficador.dibujarVarias(registro, cantidad)`.
- **Dónde se ve su efecto en el menú:**
  - **Opción 2:** un solo bucle imprime tres análisis distintos (pendiente/cortes, discriminante/vértice/raíces y amplitud/periodo).
  - **Opciones 3, 4 y 5:** la misma tabla y el mismo graficador operan sobre cualquier tipo de función sin `if`/`switch` por tipo.
- **Frase de explicación:** A través de punteros y referencias a `Funcion`, la misma llamada a `evaluar()`, `descripcion()` o `mostrarAnalisis()` ejecuta en tiempo de ejecución la versión correspondiente a la clase real de cada objeto.

---

## 2. Conceptos de apoyo presentes en el código (`// >>> APOYO:`)

| Concepto | Ubicación en `main.cpp` | Rol en el programa |
|---|---|---|
| Constructores | Líneas **73–75** (`Lineal`), **126–135** (`Cuadratica`), **210–223** (`Seno`), **346–354** (`Graficador`) | Inicializan atributos con valores válidos al crear cada objeto. |
| Destructor virtual | Líneas **26–29** (`~Funcion()`) | Garantiza la destrucción correcta de objetos derivados al hacer `delete` desde `Funcion*`. |
| Arreglo fijo | Líneas **519–522** (`Funcion* registro[3]`) y lienzo `char[21][61]` (**líneas 372, 388**) | Almacena hasta 3 punteros a funciones y la matriz ASCII del plano. |
| Memoria dinámica (`new` / `delete`) | `new` en **líneas 563–564, 567–568, 581–582, 659–662**; `delete` en `liberarRegistro` (**líneas 484–494**) | Crea la función concreta elegida en tiempo de ejecución y libera toda la memoria al borrar o salir. |
| Estructuras de control | `do-while` (**líneas 528–681**), `switch` (**líneas 547–680**), `while` y `for` en validaciones y recorridos | Controlan el menú principal, la validación repetitiva y los recorridos sobre el registro y el lienzo. |
| Validación de entradas | `leerDouble` (**líneas 413–430**) y `leerEntero` (**líneas 432–448**) | Limpian `std::cin` y descartan la línea ante entradas no numéricas como `"abc"` sin romper el programa. |

---

## 3. Recorrido sugerido para la demostración

1. **Compilar y ejecutar:**
   ```bash
   g++ -std=c++17 -Wall -Wextra -o graficador main.cpp && ./graficador
   ```
2. **Probar robustez de entradas (Apoyo):** en el menú, escribir `abc` (recuperación sin fallo) y luego elegir `2` con el registro vacío (aviso y regreso al menú).
3. **Demostrar Encapsulamiento (Pilar 2):** elegir `1` → `2` (Cuadrática) e ingresar `a = 0` (se rechaza y vuelve a pedir); completar con `a = 1, b = 0, c = -4`.
4. **Cargar los tres tipos (Herencia — Pilar 3):** elegir `7` para cargar recta (`x`), parábola (`x^2 - 4`) y seno (`3*sin(x)`) en el mismo arreglo `registro[3]`. Intentar `1` para mostrar el aviso de registro lleno.
5. **Demostrar Polimorfismo (Pilar 4):**
   - Elegir `2`: mostrar que un solo bucle imprime tres análisis matemáticos distintos.
   - Elegir `3` → función `2` → desde `-3`, hasta `3`, paso `1`: muestra la tabla de 7 filas con 2 decimales.
   - Elegir `4` → función `2`: muestra la parábola centrada con origen `+` y vértice en `(0, -4)`.
   - Elegir `5`: muestra las tres funciones superpuestas con `*`, `o`, `#`, colisiones `X` y leyenda.
6. **Demostrar Encapsulamiento en `Graficador`:** elegir `6` → ingresar `0` (rechazado) → elegir `6` → ingresar `5` → elegir `5` para ver el plano reescalado y el descarte de puntos fuera de rango.
7. **Demostrar liberación de memoria (`delete` y destructor virtual):** elegir `8` (borrar todas) y luego `0` (salir).

---

## 4. Limitaciones conocidas

- **Discontinuidad visual en pendientes pronunciadas:** al evaluar una muestra por columna en un lienzo de 61×21 caracteres, tramos muy empinados pueden verse separados verticalmente (limitación aceptada y avisada bajo el plano).
- **Capacidad fija de registro:** se admiten como máximo **3 funciones** simultáneas (`MAX_FUNCIONES = 3`).
- **Tope de filas en tablas:** `mostrarTabla` muestra como máximo **40 filas** por consulta.
- **Observaciones menores registradas en `reporte_qa.md`:**
  - Las etiquetas de extremos del eje x (`x=-rango` y `x=rango` en **líneas 337–339**) convierten `rango` a `int`, por lo que rangos decimales menores a 1 mostrarían `x=0` en los extremos (con 5, 10 y 20 es exacto).
  - En `Lineal::mostrarAnalisis` (**líneas 106–109**), el caso borde `m = 0, b = 0` (`f(x) = 0`) informa que no tiene corte con el eje x cuando en realidad coincide con todo el eje.
  - `main.cpp` suma 687 líneas (por encima del rango orientativo de 300–420 líneas de `PLAN.md`), debido a los comentarios didácticos y espaciado.

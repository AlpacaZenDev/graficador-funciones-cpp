# 📈 Graficador Educativo de Funciones en Consola (C++17)

Herramienta didáctica en consola desarrollada en **C++17** estándar para apoyar la enseñanza de álgebra y trigonometría en educación secundaria. Permite analizar, tabular y graficar en formato ASCII funciones **lineales**, **cuadráticas** y **sinusoidales**, aplicando de forma explícita los cuatro pilares de la Programación Orientada a Objetos (POO).

> **Curso:** Programación III — Educación: Matemática e Informática  
> **Equipo:** Grupo **VERDE OSCURO**

---

## ✨ Características principales

* **Análisis matemático automático:** Calcula pendiente, interceptos, raíces, vértice, discriminante ($\Delta$) y periodo ($2\pi/|B|$) según el tipo de función.
* **Tabla de valores:** Genera pares ordenados $(x, f(x))$ evaluados en un intervalo configurable.
* **Lienzo gráfico ASCII (`61 × 21`):** Renderiza hasta **3 funciones simultáneamente** (`*`, `o`, `#`) sobre ejes cartesianos e identifica puntos de intersección con el símbolo `X`.
* **Gestión segura de entrada y memoria:** Validación robusta de `std::cin`, manejo de memoria dinámica (`new` / `delete`) mediante destructor virtual y cero fugas verificadas con sanitizadores.

---

## 🧱 Arquitectura POO en el código

| Pilar / Concepto | Implementación en `main.cpp` |
| :--- | :--- |
| **Abstracción** | Clase base abstracta `Funcion` con destructor virtual y métodos virtuales puros (`evaluar`, `descripcion`, `mostrarAnalisis` con `const = 0`). |
| **Encapsulamiento** | Atributos `private` y validación de invariantes matemáticas en constructores y *setters* ($a \neq 0$ en `Cuadratica`; $A, B \neq 0$ en `Seno`; $\text{rango} > 0$ en `Graficador`). |
| **Herencia** | Clases derivadas `Lineal`, `Cuadratica` y `Seno` (`: public Funcion`) con sobrescritura verificada mediante `override`. |
| **Polimorfismo** | Despacho dinámico mediante punteros base (`Funcion* registro[3]`) y desacoplamiento en `Graficador` y `mostrarTabla` usando `const Funcion&`. |

---

## 🚀 Compilación y ejecución

Requiere un compilador compatible con **C++17** (`g++` o `clang++`) y una terminal de al menos **80 columnas** de ancho:

```bash
# Compilar con advertencias estrictas
g++ -std=c++17 -Wall -Wextra -o graficador main.cpp

# Ejecutar
./graficador

- La elección del proyecto Graficador de Funciones encaja de forma natural con la especialidad de Matemática e Informática y cubre de forma orgánica los 4 pilares de la POO que exige la sustentación.
-


---
### Términos importantes:

#### Standard Template Library (STL)
STL: la biblioteca estándar de C++ que ofrece contenedores (`vector`, `map`) y algoritmos (`sort`, `find`) genéricos mediante plantillas.

Ejemplo de código con STL:

```cpp
std::vector<int> v = {3, 1, 2};
std::sort(v.begin(), v.end());
```

Analogías:

- **Caja de herramientas prefabricada:** en lugar de fabricar tu propio martillo y sierra, usas las que ya vienen estandarizadas.

#### Desarrollo con subagentes
Subagentes: existen dos formas de orquestarlos:

 - **Ejecución en paralelo:** Útil en equipos industriales donde la velocidad prima (como hicimos con A2 y A3 porque ninguno dependía del otro).   
 - **Ejecución secuencial paso a paso:** Es la mejor estrategia cuando estás aprendiendo un lenguaje y diriges la arquitectura. Como serás tú quien realice el code review, ir bloque por bloque te permite auditar cada pieza antes de agregar complejidad.


---

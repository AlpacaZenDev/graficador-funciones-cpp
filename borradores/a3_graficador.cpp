// ============================================================================
// S4: Clase Graficador (lienzo ASCII)
// ============================================================================

class Graficador {
private:
    // >>> PILAR 2: ENCAPSULAMIENTO
    // El rango del plano es privado para impedir valores no positivos.
    double rango;

    // Prepara el lienzo vacio con los ejes x, y y el origen '+'.
    void inicializarLienzo(char lienzo[ALTO_LIENZO][ANCHO_LIENZO]) const {
        for (int fila = 0; fila < ALTO_LIENZO; ++fila) {
            for (int col = 0; col < ANCHO_LIENZO; ++col) {
                lienzo[fila][col] = ' ';
            }
        }
        int filaCentro = ALTO_LIENZO / 2;
        int colCentro = ANCHO_LIENZO / 2;
        for (int col = 0; col < ANCHO_LIENZO; ++col) {
            lienzo[filaCentro][col] = '-';
        }
        for (int fila = 0; fila < ALTO_LIENZO; ++fila) {
            lienzo[fila][colCentro] = '|';
        }
        lienzo[filaCentro][colCentro] = '+';
    }

    // >>> PILAR 4: POLIMORFISMO
    // Traza cualquier Funcion evaluando f.evaluar(x) mediante referencia a la base.
    void trazarFuncion(char lienzo[ALTO_LIENZO][ANCHO_LIENZO],
                       const Funcion& f,
                       char simbolo) const {
        for (int col = 0; col < ANCHO_LIENZO; ++col) {
            double x = -rango + (2.0 * rango * col) / (ANCHO_LIENZO - 1);
            double y = f.evaluar(x);

            // Descarta valores no finitos o fuera del rango vertical del plano
            if (std::isnan(y) || std::isinf(y) || y < -rango || y > rango) {
                continue;
            }

            double filaReal = ((rango - y) / (2.0 * rango)) * (ALTO_LIENZO - 1);
            int fila = static_cast<int>(std::round(filaReal));
            if (fila < 0 || fila >= ALTO_LIENZO) {
                continue;
            }

            char actual = lienzo[fila][col];
            if (actual == ' ' || actual == '-' || actual == '|' || actual == '+') {
                lienzo[fila][col] = simbolo;
            } else {
                lienzo[fila][col] = 'X';
            }
        }
    }

    // Imprime el lienzo, las etiquetas de extremos en x y la escala actual.
    void imprimirLienzo(const char lienzo[ALTO_LIENZO][ANCHO_LIENZO]) const {
        std::cout << "\n";
        for (int fila = 0; fila < ALTO_LIENZO; ++fila) {
            for (int col = 0; col < ANCHO_LIENZO; ++col) {
                std::cout << lienzo[fila][col];
            }
            std::cout << "\n";
        }
        std::cout << std::left << std::setw(28) << ("x=" + std::to_string(static_cast<int>(-rango)))
                  << std::setw(28) << "x=0"
                  << "x=" << static_cast<int>(rango) << std::right << "\n";
        std::cout << "Escala: x e y en [" << -rango << ", " << rango
                  << "] (tramos muy empinados pueden verse discontinuos)\n";
    }

public:
    // >>> APOYO: constructor
    // Crea el graficador con rango por defecto 10; si recibe <= 0, avisa y usa 10.
    Graficador(double rangoInicial = 10.0) : rango(10.0) {
        if (rangoInicial <= 0.0) {
            std::cout << "Aviso: el rango debe ser mayor que 0. Se asigna rango = 10.\n";
        } else {
            rango = rangoInicial;
        }
    }

    // >>> PILAR 2: ENCAPSULAMIENTO
    // Getter y setter con validacion para proteger la escala del plano.
    double getRango() const { return rango; }

    bool setRango(double nuevoRango) {
        if (nuevoRango <= 0.0) {
            std::cout << "Error: el rango del plano debe ser mayor que 0.\n";
            return false;
        }
        rango = nuevoRango;
        return true;
    }

    // >>> PILAR 4: POLIMORFISMO
    // Dibuja una sola funcion recibida como referencia constante a la clase base.
    void dibujar(const Funcion& f) const {
        char lienzo[ALTO_LIENZO][ANCHO_LIENZO];
        inicializarLienzo(lienzo);
        trazarFuncion(lienzo, f, '*');
        imprimirLienzo(lienzo);
        std::cout << "Leyenda:\n";
        std::cout << "  * : " << f.descripcion() << "\n";
    }

    // >>> PILAR 4: POLIMORFISMO
    // Dibuja hasta 3 funciones superpuestas usando un arreglo de punteros a Funcion.
    void dibujarVarias(Funcion* const lista[], int n) const {
        if (n <= 0) {
            std::cout << "No hay funciones para graficar.\n";
            return;
        }
        const char simbolos[3] = {'*', 'o', '#'};
        char lienzo[ALTO_LIENZO][ANCHO_LIENZO];
        inicializarLienzo(lienzo);

        int limite = (n > 3) ? 3 : n;
        for (int i = 0; i < limite; ++i) {
            if (lista[i] != nullptr) {
                trazarFuncion(lienzo, *lista[i], simbolos[i]);
            }
        }

        imprimirLienzo(lienzo);
        std::cout << "Leyenda:\n";
        for (int i = 0; i < limite; ++i) {
            if (lista[i] != nullptr) {
                std::cout << "  " << simbolos[i] << " : " << lista[i]->descripcion() << "\n";
            }
        }
        std::cout << "  X : coincidencia de dos o mas funciones\n";
    }
};

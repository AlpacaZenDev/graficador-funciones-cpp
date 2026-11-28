// ============================================================================
// S1: Inclusiones y constantes globales
// ============================================================================

#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>

// Constante matematica propia para evitar depender de M_PI (no estandar en C++17)
const double PI = 3.14159265358979;

// Dimensiones fijas del lienzo ASCII (61x21 cabe en una terminal de 80 columnas)
const int ANCHO_LIENZO = 61;
const int ALTO_LIENZO = 21;

// ============================================================================
// S2: Clase base abstracta Funcion
// ============================================================================

// >>> PILAR 1: ABSTRACCION
// Define el contrato comun que toda funcion matematica debe cumplir.
// Al contener metodos virtuales puros, no se puede instanciar directamente.
class Funcion {
public:
    // >>> PILAR 1: ABSTRACCION
    // Destructor virtual con cuerpo vacio para liberar correctamente objetos
    // derivados cuando se destruyen a traves de un puntero a la clase base.
    virtual ~Funcion() {}

    // >>> PILAR 1: ABSTRACCION
    // Metodo virtual puro: calcula y devuelve el valor de f(x) para un x dado.
    virtual double evaluar(double x) const = 0;

    // >>> PILAR 1: ABSTRACCION
    // Metodo virtual puro: devuelve la formula de la funcion con sus coeficientes actuales.
    virtual std::string descripcion() const = 0;

    // >>> PILAR 1: ABSTRACCION
    // Metodo virtual puro: imprime por consola el analisis matematico propio de cada funcion.
    virtual void mostrarAnalisis() const = 0;
};

// ============================================================================
// S3: Clases derivadas Lineal, Cuadratica y Seno
// ============================================================================

// Funcion auxiliar para mostrar numeros sin ceros decimales innecesarios
std::string formatearCoef(double valor) {
    if (valor == 0.0) {
        return "0";
    }
    std::string texto = std::to_string(valor);
    while (!texto.empty() && texto.back() == '0') {
        texto.pop_back();
    }
    if (!texto.empty() && texto.back() == '.') {
        texto.pop_back();
    }
    return texto;
}

// >>> PILAR 3: HERENCIA
// Lineal hereda publicamente de Funcion y cumple su contrato abstracto.
class Lineal : public Funcion {
private:
    // >>> PILAR 2: ENCAPSULAMIENTO
    // Atributos privados: solo se leen o modifican mediante getters y setters.
    double m;
    double b;

public:
    // >>> APOYO: constructor
    // Inicializa la pendiente m y la ordenada al origen b.
    Lineal(double mInicial, double bInicial) : m(mInicial), b(bInicial) {}

    // >>> PILAR 2: ENCAPSULAMIENTO
    // Getters y setters para acceder de forma controlada a los coeficientes.
    double getM() const { return m; }
    double getB() const { return b; }
    void setM(double nuevoM) { m = nuevoM; }
    void setB(double nuevoB) { b = nuevoB; }

    // >>> PILAR 3: HERENCIA
    // Sobrescribe evaluar() para calcular f(x) = m*x + b.
    double evaluar(double x) const override {
        return m * x + b;
    }

    // >>> PILAR 3: HERENCIA
    // Sobrescribe descripcion() para devolver la formula legible de la recta.
    std::string descripcion() const override {
        std::string signoB = (b >= 0.0) ? " + " : " - ";
        return "f(x) = " + formatearCoef(m) + "x" + signoB + formatearCoef(std::fabs(b));
    }

    // >>> PILAR 3: HERENCIA
    // Sobrescribe mostrarAnalisis() con pendiente y cortes con los ejes.
    void mostrarAnalisis() const override {
        std::cout << "  Tipo: Lineal\n";
        std::cout << "  Pendiente (m): " << m << "\n";
        std::cout << "  Corte con eje y: (0, " << b << ")\n";
        if (m != 0.0) {
            double raiz = -b / m;
            if (raiz == 0.0) {
                raiz = 0.0;
            }
            std::cout << "  Corte con eje x: (" << raiz << ", 0)\n";
        } else {
            std::cout << "  Corte con eje x: No tiene (recta horizontal)\n";
        }
    }
};

// >>> PILAR 3: HERENCIA
// Cuadratica hereda publicamente de Funcion para representar parabolas.
class Cuadratica : public Funcion {
private:
    // >>> PILAR 2: ENCAPSULAMIENTO
    // Coeficientes protegidos para garantizar que 'a' nunca sea 0.
    double a;
    double b;
    double c;

public:
    // >>> APOYO: constructor
    // Inicializa a, b y c; si a es 0, avisa y asigna 1 por defecto.
    Cuadratica(double aInicial, double bInicial, double cInicial)
        : a(1.0), b(bInicial), c(cInicial) {
        if (aInicial == 0.0) {
            std::cout << "Aviso: en una cuadratica 'a' no puede ser 0. Se asigna a = 1.\n";
        } else {
            a = aInicial;
        }
    }

    // >>> PILAR 2: ENCAPSULAMIENTO
    // Getters y setters con validacion para mantener a != 0.
    double getA() const { return a; }
    double getB() const { return b; }
    double getC() const { return c; }

    bool setA(double nuevoA) {
        if (nuevoA == 0.0) {
            std::cout << "Error: el coeficiente 'a' no puede ser 0 en una funcion cuadratica.\n";
            return false;
        }
        a = nuevoA;
        return true;
    }

    void setB(double nuevoB) { b = nuevoB; }
    void setC(double nuevoC) { c = nuevoC; }

    // >>> PILAR 3: HERENCIA
    // Sobrescribe evaluar() para calcular f(x) = a*x^2 + b*x + c.
    double evaluar(double x) const override {
        return a * x * x + b * x + c;
    }

    // >>> PILAR 3: HERENCIA
    // Sobrescribe descripcion() para devolver la formula de la parabola.
    std::string descripcion() const override {
        std::string signoB = (b >= 0.0) ? " + " : " - ";
        std::string signoC = (c >= 0.0) ? " + " : " - ";
        return "f(x) = " + formatearCoef(a) + "x^2"
             + signoB + formatearCoef(std::fabs(b)) + "x"
             + signoC + formatearCoef(std::fabs(c));
    }

    // >>> PILAR 3: HERENCIA
    // Sobrescribe mostrarAnalisis() con discriminante, vertice y raices reales.
    void mostrarAnalisis() const override {
        double discriminante = b * b - 4.0 * a * c;
        double vx = -b / (2.0 * a);
        if (vx == 0.0) {
            vx = 0.0;
        }
        double vy = evaluar(vx);

        std::cout << "  Tipo: Cuadratica\n";
        std::cout << "  Discriminante: " << discriminante << "\n";
        std::cout << "  Vertice: (" << vx << ", " << vy << ")\n";
        if (discriminante > 0.0) {
            double r1 = (-b - std::sqrt(discriminante)) / (2.0 * a);
            double r2 = (-b + std::sqrt(discriminante)) / (2.0 * a);
            std::cout << "  Raices reales: x1 = " << r1 << ", x2 = " << r2 << "\n";
        } else if (discriminante == 0.0) {
            double r = -b / (2.0 * a);
            if (r == 0.0) {
                r = 0.0;
            }
            std::cout << "  Raiz real doble: x = " << r << "\n";
        } else {
            std::cout << "  Raices reales: No tiene raices reales\n";
        }
    }
};

// >>> PILAR 3: HERENCIA
// Seno hereda publicamente de Funcion para representar ondas sinusoidales.
class Seno : public Funcion {
private:
    // >>> PILAR 2: ENCAPSULAMIENTO
    // Amplitud A y frecuencia B privadas para exigir que ambas sean distintas de 0.
    double A;
    double B;

public:
    // >>> APOYO: constructor
    // Inicializa A y B; si alguno es 0, avisa y deja 1 por defecto.
    Seno(double aInicial, double bInicial) : A(1.0), B(1.0) {
        if (aInicial == 0.0) {
            std::cout << "Aviso: en seno 'A' no puede ser 0. Se asigna A = 1.\n";
        } else {
            A = aInicial;
        }
        if (bInicial == 0.0) {
            std::cout << "Aviso: en seno 'B' no puede ser 0. Se asigna B = 1.\n";
        } else {
            B = bInicial;
        }
    }

    // >>> PILAR 2: ENCAPSULAMIENTO
    // Getters y setters con validacion para mantener A != 0 y B != 0.
    double getA() const { return A; }
    double getB() const { return B; }

    bool setA(double nuevoA) {
        if (nuevoA == 0.0) {
            std::cout << "Error: el coeficiente 'A' no puede ser 0 en la funcion seno.\n";
            return false;
        }
        A = nuevoA;
        return true;
    }

    bool setB(double nuevoB) {
        if (nuevoB == 0.0) {
            std::cout << "Error: el coeficiente 'B' no puede ser 0 en la funcion seno.\n";
            return false;
        }
        B = nuevoB;
        return true;
    }

    // >>> PILAR 3: HERENCIA
    // Sobrescribe evaluar() para calcular f(x) = A*sin(B*x).
    double evaluar(double x) const override {
        return A * std::sin(B * x);
    }

    // >>> PILAR 3: HERENCIA
    // Sobrescribe descripcion() para devolver la formula de la funcion seno.
    std::string descripcion() const override {
        return "f(x) = " + formatearCoef(A) + "*sin(" + formatearCoef(B) + "x)";
    }

    // >>> PILAR 3: HERENCIA
    // Sobrescribe mostrarAnalisis() con amplitud y periodo 2*PI/|B|.
    void mostrarAnalisis() const override {
        double amplitud = std::fabs(A);
        double periodo = (2.0 * PI) / std::fabs(B);
        std::cout << "  Tipo: Seno\n";
        std::cout << "  Amplitud: " << amplitud << "\n";
        std::cout << "  Periodo: " << std::fixed << std::setprecision(2) << periodo
                  << std::defaultfloat << "\n";
    }
};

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

// ============================================================================
// S5: Funciones libres de apoyo (lectura validada, tabla y liberacion)
// ============================================================================

// >>> APOYO: validacion de entradas
// Lee un numero real por consola; si el usuario ingresa texto invalido, limpia
// el flujo, descarta el resto de la linea y vuelve a pedir el dato.
double leerDouble(const std::string& mensaje) {
    double valor = 0.0;
    while (true) {
        std::cout << mensaje;
        if (std::cin >> valor) {
            return valor;
        }
        if (std::cin.eof()) {
            return 0.0;
        }
        std::cout << "Entrada invalida. Ingrese un numero valido.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

// >>> APOYO: validacion de entradas
// Lee un numero entero por consola con recuperacion ante entradas no numericas.
int leerEntero(const std::string& mensaje) {
    int valor = 0;
    while (true) {
        std::cout << mensaje;
        if (std::cin >> valor) {
            return valor;
        }
        if (std::cin.eof()) {
            return 0;
        }
        std::cout << "Entrada invalida. Ingrese un numero entero.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

// >>> PILAR 4: POLIMORFISMO
// Genera una tabla x / f(x) con 2 decimales para cualquier Funcion mediante
// referencia a la clase base, validando rango y tope de 40 filas.
void mostrarTabla(const Funcion& f, double desde, double hasta, double paso) {
    if (desde >= hasta) {
        std::cout << "Error: el valor 'desde' debe ser menor que 'hasta'.\n";
        return;
    }
    if (paso <= 0.0) {
        std::cout << "Error: el 'paso' debe ser mayor que 0.\n";
        return;
    }

    std::cout << "\nTabla de valores para " << f.descripcion() << "\n";
    std::cout << std::setw(12) << "x" << " | " << std::setw(12) << "f(x)" << "\n";
    std::cout << "-------------+-------------\n";

    std::cout << std::fixed << std::setprecision(2);
    const int MAX_FILAS = 40;
    int filas = 0;
    double x = desde;

    while (x <= hasta + 1e-9 && filas < MAX_FILAS) {
        std::cout << std::setw(12) << x << " | " << std::setw(12) << f.evaluar(x) << "\n";
        ++filas;
        x = desde + filas * paso;
    }
    std::cout << std::defaultfloat;

    if (filas == MAX_FILAS && x <= hasta + 1e-9) {
        std::cout << "Aviso: se alcanzo el limite maximo de 40 filas.\n";
    }
}

// >>> APOYO: new/delete
// >>> PILAR 4: POLIMORFISMO
// Libera todas las funciones del registro en un unico bucle a traves de punteros
// a la base (invocando el destructor virtual). Reutilizado al borrar y al salir.
void liberarRegistro(Funcion* registro[], int& cantidad) {
    for (int i = 0; i < cantidad; ++i) {
        delete registro[i];
        registro[i] = nullptr;
    }
    cantidad = 0;
}

// >>> PILAR 4: POLIMORFISMO
// Lista las funciones registradas usando descripcion() y devuelve el indice elegido.
int elegirFuncion(Funcion* const registro[], int cantidad) {
    std::cout << "\nFunciones disponibles:\n";
    for (int i = 0; i < cantidad; ++i) {
        std::cout << "  " << (i + 1) << ") " << registro[i]->descripcion() << "\n";
    }
    int seleccion = leerEntero("Elija el numero de funcion: ");
    while (seleccion < 1 || seleccion > cantidad) {
        if (std::cin.eof()) {
            return 0;
        }
        std::cout << "Opcion fuera de rango. Elija entre 1 y " << cantidad << ".\n";
        seleccion = leerEntero("Elija el numero de funcion: ");
    }
    return seleccion - 1;
}

// ============================================================================
// S6: Registro de funciones y menu principal en main
// ============================================================================

int main() {
    // >>> APOYO: arreglo
    // Arreglo fijo de punteros a la clase base para almacenar hasta 3 funciones.
    const int MAX_FUNCIONES = 3;
    Funcion* registro[MAX_FUNCIONES] = {nullptr, nullptr, nullptr};
    int cantidad = 0;
    Graficador graficador(10.0);

    int opcion = -1;

    // >>> APOYO: estructuras de control
    // Bucle principal del menu hasta que el usuario elija 0 (Salir).
    do {
        std::cout << "\n=== GRAFICADOR DE FUNCIONES ===\n";
        std::cout << "1) Agregar funcion\n";
        std::cout << "2) Ver funciones registradas y su analisis\n";
        std::cout << "3) Tabla de valores de una funcion\n";
        std::cout << "4) Graficar una funcion\n";
        std::cout << "5) Graficar todas superpuestas\n";
        std::cout << "6) Cambiar escala del plano (actual: " << graficador.getRango() << ")\n";
        std::cout << "7) Cargar funciones de ejemplo\n";
        std::cout << "8) Borrar todas las funciones\n";
        std::cout << "0) Salir\n";

        opcion = leerEntero("Seleccione una opcion: ");
        if (std::cin.eof()) {
            break;
        }

        // >>> APOYO: estructuras de control
        switch (opcion) {
            case 1: {
                if (cantidad >= MAX_FUNCIONES) {
                    std::cout << "Aviso: el registro esta lleno (maximo 3 funciones).\n";
                    break;
                }
                std::cout << "\nTipo de funcion a agregar:\n";
                std::cout << "  1) Lineal: f(x) = m*x + b\n";
                std::cout << "  2) Cuadratica: f(x) = a*x^2 + b*x + c\n";
                std::cout << "  3) Seno: f(x) = A*sin(B*x)\n";
                int tipo = leerEntero("Elija el tipo (1-3): ");

                if (tipo == 1) {
                    double m = leerDouble("Ingrese m: ");
                    double b = leerDouble("Ingrese b: ");
                    // >>> APOYO: new/delete
                    registro[cantidad++] = new Lineal(m, b);
                    std::cout << "Funcion agregada: " << registro[cantidad - 1]->descripcion() << "\n";
                } else if (tipo == 2) {
                    // >>> APOYO: new/delete
                    Cuadratica* f = new Cuadratica(1.0, 0.0, 0.0);
                    double a = leerDouble("Ingrese a (distinto de 0): ");
                    while (!f->setA(a)) {
                        if (std::cin.eof()) {
                            break;
                        }
                        a = leerDouble("Ingrese a (distinto de 0): ");
                    }
                    f->setB(leerDouble("Ingrese b: "));
                    f->setC(leerDouble("Ingrese c: "));
                    registro[cantidad++] = f;
                    std::cout << "Funcion agregada: " << registro[cantidad - 1]->descripcion() << "\n";
                } else if (tipo == 3) {
                    // >>> APOYO: new/delete
                    Seno* f = new Seno(1.0, 1.0);
                    double A = leerDouble("Ingrese A (distinto de 0): ");
                    while (!f->setA(A)) {
                        if (std::cin.eof()) {
                            break;
                        }
                        A = leerDouble("Ingrese A (distinto de 0): ");
                    }
                    double B = leerDouble("Ingrese B (distinto de 0): ");
                    while (!f->setB(B)) {
                        if (std::cin.eof()) {
                            break;
                        }
                        B = leerDouble("Ingrese B (distinto de 0): ");
                    }
                    registro[cantidad++] = f;
                    std::cout << "Funcion agregada: " << registro[cantidad - 1]->descripcion() << "\n";
                } else {
                    std::cout << "Tipo no valido. Regresando al menu.\n";
                }
                break;
            }
            case 2: {
                if (cantidad == 0) {
                    std::cout << "Aviso: no hay funciones registradas.\n";
                    break;
                }
                // >>> PILAR 4: POLIMORFISMO
                // Un solo bucle recorre registro[] mediante punteros a Funcion;
                // cada objeto responde segun su clase concreta.
                for (int i = 0; i < cantidad; ++i) {
                    std::cout << "\n[" << (i + 1) << "] " << registro[i]->descripcion() << "\n";
                    registro[i]->mostrarAnalisis();
                }
                break;
            }
            case 3: {
                if (cantidad == 0) {
                    std::cout << "Aviso: no hay funciones registradas.\n";
                    break;
                }
                int idx = elegirFuncion(registro, cantidad);
                double desde = leerDouble("Desde x = ");
                double hasta = leerDouble("Hasta x = ");
                double paso = leerDouble("Paso = ");
                mostrarTabla(*registro[idx], desde, hasta, paso);
                break;
            }
            case 4: {
                if (cantidad == 0) {
                    std::cout << "Aviso: no hay funciones registradas.\n";
                    break;
                }
                int idx = elegirFuncion(registro, cantidad);
                // >>> PILAR 4: POLIMORFISMO
                graficador.dibujar(*registro[idx]);
                break;
            }
            case 5: {
                if (cantidad == 0) {
                    std::cout << "Aviso: no hay funciones registradas.\n";
                    break;
                }
                // >>> PILAR 4: POLIMORFISMO
                graficador.dibujarVarias(registro, cantidad);
                break;
            }
            case 6: {
                std::cout << "Escalas sugeridas: 5, 10 o 20.\n";
                double nuevoRango = leerDouble("Ingrese nuevo rango (> 0): ");
                if (graficador.setRango(nuevoRango)) {
                    std::cout << "Escala actualizada a [" << -nuevoRango << ", " << nuevoRango << "].\n";
                }
                break;
            }
            case 7: {
                liberarRegistro(registro, cantidad);
                // >>> APOYO: new/delete
                registro[cantidad++] = new Lineal(1.0, 0.0);
                registro[cantidad++] = new Cuadratica(1.0, 0.0, -4.0);
                registro[cantidad++] = new Seno(3.0, 1.0);
                std::cout << "Se cargaron 3 funciones de ejemplo.\n";
                break;
            }
            case 8: {
                if (cantidad == 0) {
                    std::cout << "Aviso: no hay funciones registradas para borrar.\n";
                } else {
                    liberarRegistro(registro, cantidad);
                    std::cout << "Todas las funciones fueron borradas.\n";
                }
                break;
            }
            case 0:
                std::cout << "Saliendo del graficador...\n";
                break;
            default:
                std::cout << "Opcion no valida. Elija entre 0 y 8.\n";
                break;
        }
    } while (opcion != 0);

    // Libera toda la memoria dinamica antes de terminar el programa
    liberarRegistro(registro, cantidad);
    return 0;
}

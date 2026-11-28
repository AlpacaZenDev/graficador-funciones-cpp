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

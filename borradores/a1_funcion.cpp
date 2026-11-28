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

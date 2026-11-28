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

/*********************************************************************************************************************
Copyright 2016-2025, Laboratorio de Microprocesadores
Facultad de Ciencias Exactas y Tecnologia
Universidad Nacional de Tucuman
http://www.microprocesadores.unt.edu.ar/

Copyright (c) 2026, Elian Leandro Aramallo Guantay <aramallog.elian@gmail.com>

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

SPDX-License-Identifier: MIT
*************************************************************************************************/
#include <stdio.h>
#include "calculadora.h"

/* --- Implementación de las Estrategias (Callbacks) --- */
/* Estas funciones definen el comportamiento de las operaciones que se agregarán a la calculadora */

static int Suma(int a, int b) {
    return a + b;
}

static int Resta(int a, int b) {
    return a - b;
}

static int Multiplicacion(int a, int b) {
    return a * b;
}

static int Division(int a, int b) {
    if (b == 0) {
        printf("Error: Division por cero.\n");
        return 0;
    }
    return a / b;
}

/* --- Programa Principal --- */

int main(void) {
    // 1. Se crea una calculadora abstracta que inicialmente no sabe hacer ninguna operación
    calculadora_t mi_calculadora = CrearCalculadora();

    if (mi_calculadora == NULL) {
        printf("Error al crear la calculadora.\n");
        return 1;
    }

    // 2. Se agregan dinámicamente las operaciones básicas
    AgregarOperacion(mi_calculadora, '+', Suma);
    AgregarOperacion(mi_calculadora, '-', Resta);
    AgregarOperacion(mi_calculadora, '*', Multiplicacion);
    AgregarOperacion(mi_calculadora, '/', Division);

    // 3. Se prueba la calculadora efectuando un cálculo con cada operación registrada
    printf("--- Pruebas de la Calculadora ---\n");
    printf("Suma           (15 + 5): %d\n", Calcular(mi_calculadora, "15 + 5"));
    printf("Resta          (15 - 5): %d\n", Calcular(mi_calculadora, "15 - 5"));
    printf("Multiplicacion (15 * 5): %d\n", Calcular(mi_calculadora, "15 * 5"));
    printf("Division       (15 / 5): %d\n", Calcular(mi_calculadora, "15 / 5"));
    
    // Prueba de una operación no registrada (para demostrar la abstracción)
    printf("Modulo         (15 %% 5): %d (0 = operacion no encontrada)\n", Calcular(mi_calculadora, "15 % 5"));

    return 0;
}
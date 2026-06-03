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
#include "calculadora.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * @brief Estructura privada para representar un nodo en la lista de operaciones.
 * * Implementa una lista simple enlazada que permite agregar una cantidad 
 * dinámica de estrategias (operaciones) a la calculadora.
 */
typedef struct operacion_s {
    char operador;                  /**< Carácter que identifica la operación (ej. '+', '*') */
    funcion_operacion_t funcion;    /**< Puntero a la función que implementa la operación */
    struct operacion_s *siguiente;  /**< Puntero al siguiente nodo de la lista enlazada */
} * operacion_t;

/**
 * @brief Definición privada de la instancia de la calculadora.
 * * Oculta los detalles de implementación al usuario final, exponiendo solo el 
 * puntero en el archivo de cabecera.
 */
struct calculadora_s {
    operacion_t operaciones; /**< Puntero al primer elemento de la lista dinámica de operaciones */
};

/* --- Implementación de Métodos Públicos --- */

calculadora_t CrearCalculadora(void) {
    calculadora_t calc = malloc(sizeof(struct calculadora_s));
    
    if (calc != NULL) {
        // La calculadora nace sin saber hacer ninguna operación
        calc->operaciones = NULL;
    }
    
    return calc;
}

bool AgregarOperacion(calculadora_t calc, char operador, funcion_operacion_t funcion) {
    if (calc == NULL || funcion == NULL) {
        return false;
    }

    // Creamos el nuevo nodo para la operación
    operacion_t nueva_operacion = malloc(sizeof(struct operacion_s));
    if (nueva_operacion == NULL) {
        return false;
    }

    // Inicializamos el nodo
    nueva_operacion->operador = operador;
    nueva_operacion->funcion = funcion;
    
    // Insertamos la nueva operación al inicio de la lista enlazada
    nueva_operacion->siguiente = calc->operaciones;
    calc->operaciones = nueva_operacion;

    return true;
}

int Calcular(calculadora_t calc, char * operacion_ingresada) {
    if (calc == NULL || operacion_ingresada == NULL) {
        return 0; // Se podría manejar el error de otra forma según requerimientos
    }

    int operando_a = 0;
    int operando_b = 0;
    char operador_detectado = '\0';

    // El programa identifica los operandos y el operador en la cadena ingresada 
    if (sscanf(operacion_ingresada, "%d %c %d", &operando_a, &operador_detectado, &operando_b) != 3) {
        // Falla si no logra leer el formato esperado (ej. "5 + 3")
        return 0; 
    }

    // Buscamos el operador en la tabla dinámica (lista enlazada) 
    operacion_t actual = calc->operaciones;
    while (actual != NULL) {
        if (actual->operador == operador_detectado) {
            // Se encontró la operación, ejecutamos el callback (estrategia)
            return actual->funcion(operando_a, operando_b);
        }
        actual = actual->siguiente;
    }

    // Si llega aquí, significa que la calculadora no conoce el operador ingresado
    return 0; 
}
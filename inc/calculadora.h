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
#ifndef CALCULADORA_H
#define CALCULADORA_H

#include <stdbool.h>

/**
 * @file calculadora.h
 * @brief Interfaz pública de una calculadora abstracta utilizando el Patrón Estrategia.
 * * Permite instanciar una calculadora, enseñarle operaciones dinámicamente y 
 * solicitar la evaluación de expresiones matemáticas.
 */

/**
 * @brief Tipo de dato opaco que representa la instancia de la calculadora.
 * * Se define como un puntero a una estructura privada implementada en el archivo fuente.
 */
typedef struct calculadora_s * calculadora_t;

/**
 * @brief Tipo de dato para el puntero a la función (callback) de una operación.
 * * Interfaz que deben cumplir todas las operaciones concretas (estrategias) que 
 * se agreguen a la calculadora.
 * * @param a Primer operando.
 * @param b Segundo operando.
 * @return Resultado de ejecutar la operación sobre los operandos.
 */
typedef int (*funcion_operacion_t)(int a, int b);

/**
 * @brief Constructor de la clase calculadora.
 * * Crea una nueva instancia de una calculadora en un estado inicial, 
 * sin operaciones registradas.
 * * @return Puntero a la nueva instancia de calculadora creada.
 */
calculadora_t CrearCalculadora(void);

/**
 * @brief Agrega una nueva operación a la calculadora.
 * * Permite definir de forma dinámica una nueva operación vinculando un 
 * símbolo (operador) con una función que implementa la lógica (estrategia).
 * * @param calc Puntero a la instancia de la calculadora.
 * @param operador Carácter que identifica a la operación (ej. '+', '-').
 * @param funcion Puntero a la función que resuelve la operación.
 * @return true si la operación se agregó correctamente, false en caso de error.
 */
bool AgregarOperacion(calculadora_t calc, char operador, funcion_operacion_t funcion);

/**
 * @brief Evalúa una cadena matemática, identificando operandos y operador para calcularla.
 * * Busca en la tabla dinámica de operaciones aquella que corresponda al operador
 * detectado y ejecuta la función asociada.
 * * @param calc Puntero a la instancia de la calculadora.
 * @param operacion_ingresada Cadena de texto con la operación a resolver.
 * @return Resultado numérico de la operación.
 */
int Calcular(calculadora_t calc, char * operacion_ingresada);

#endif /* CALCULADORA_H */
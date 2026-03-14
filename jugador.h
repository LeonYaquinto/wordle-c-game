#ifndef JUGADOR_H
#define JUGADOR_H
#include "basedatos.h"

int contiene_letra(char* palabra, char letra);

char* primer_intento(Palabra* base_datos, int tamano_base);

void inicializar_base_datos(Palabra* base_datos, int tamano_base);

void imprimir_resultado(char* intento, char* palabra_secreta);

void imprimir_letra_con_color(char letra, char resultado);

void actualizar_sugerencias(Palabra* base_datos, int* tamano_base, char* intento, char* resultado);

int contar_letras_comunes(char* palabra1, char* palabra2);

char* elegir_siguiente_intento(Palabra* base_datos, int tamano_base);

#endif

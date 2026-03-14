#ifndef JUGABLE_H
#define JUGABLE_H
#include "basedatos.h"
#include "jugador.h"

void generar_resultado(char* intento, char* palabra_secreta, char* resultado);

void jugar_wordle(Palabra* base_datos, int tamano_base, char* palabra_secreta);

#endif

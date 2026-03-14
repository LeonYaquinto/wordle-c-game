#include "jugable.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void generar_resultado(char* intento, char* palabra_secreta, char* resultado) {
    int letras_verdes[5] = {0};  
    int letras_usadas[5] = {0};  

    for (int i = 0; i < 5; i++) {
        if (intento[i] == palabra_secreta[i]) {
            resultado[i] = 'G';  
            letras_verdes[i] = 1;  
            letras_usadas[i] = 1;  
        } else {
            resultado[i] = 'X';  
        }
    }

    for (int i = 0; i < 5; i++) {
        if (resultado[i] == 'G') {
            continue;  
        }

        for (int j = 0; j < 5; j++) {
            if (i != j && intento[i] == palabra_secreta[j] && !letras_verdes[j] && !letras_usadas[j]) {
                resultado[i] = 'Y';  
                letras_usadas[j] = 1;  
                break;
            }
        }
    }
}//esta función diría que bien

void jugar_wordle(Palabra* base_datos, int tamano_base, char* palabra_secreta) {
    char* intento = (char*)malloc(6 * sizeof(char));  
    char* resultado = (char*)malloc(6 * sizeof(char));  
    if (intento == NULL || resultado == NULL) {
        printf("Error al asignar memoria.\n");
        return;
    }

    resultado[5] = '\0';  //Agrega el terminador
    int intentos_restantes = 6; //inicializa los intentos restantes en 6

    strcpy(intento, primer_intento(base_datos, tamano_base)); //inicializa el intento con la primer palabra de la base de datos
    printf("Primer intento: %s\n", intento);

    while (intentos_restantes > 0) {
        intentos_restantes--;

        generar_resultado(intento, palabra_secreta, resultado);//compara el intento con la palabra secreta y genera el resultado (colores de las letras)
        printf("Resultado: %s\n", resultado);

        if (strcmp(resultado, "GGGGG") == 0) {
            printf("¡La máquina ha adivinado la palabra secreta: %s!\n", intento);
            free(intento);  
            free(resultado);  
            return;
        }//verifica si se adivino la palabra

        actualizar_sugerencias(base_datos, &tamano_base, intento, resultado);

        char* siguiente_intento = elegir_siguiente_intento(base_datos, tamano_base);//siguiente intento :V
        if (siguiente_intento == NULL) {
            printf("No hay más sugerencias disponibles.\n");
            break;
        }
        strcpy(intento, siguiente_intento); //actualiza el intento con el nuevo intento que se analizara al volver a empezar el bucle
        printf("Siguiente intento: %s\n", intento);
        free(siguiente_intento);  
    }

    printf("La máquina no ha podido adivinar la palabra secreta: %s\n", palabra_secreta);//si no se gana en el bucle efesota chicos

    free(intento);  
    free(resultado);  
}

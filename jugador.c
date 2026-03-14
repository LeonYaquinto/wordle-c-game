#include "jugador.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* primer_intento(Palabra* base_datos, int tamano_base) {
    char* intento = (char*)malloc(6 * sizeof(char));
    if (intento == NULL) {
        return NULL;
    }
    strcpy(intento, base_datos[0].palabra);
    return intento;
}//copia la palabra de la posicion 0 del arrelgo en el intento

void inicializar_base_datos(Palabra* base_datos, int tamano_base) {
    for (int i = 0; i < tamano_base; i++) {
        base_datos[i].descartada = 0;
    }
}//pone a todas las palabras sin descartar

void imprimir_letra_con_color(char letra, char resultado) {
    switch (resultado) {
        case 'G':
            printf("\033[42m%c\033[0m", letra);
            break;
        case 'Y':
            printf("\033[43m%c\033[0m", letra);
            break;
        case 'X':
            printf("\033[100m%c\033[0m", letra);
            break;
        default:
            printf("%c", letra);
            break;
    }
}

void imprimir_resultado(char* intento, char* palabra_secreta) {
    char resultado[5];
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

    for (int i = 0; i < 5; i++) {
        imprimir_letra_con_color(intento[i], resultado[i]);
    }
    printf("\n");
}//esta funcion esta mal porque se encarga de vuelta de chequear el color de las letras, es al pedo

void actualizar_sugerencias(Palabra* base_datos, int* tamano_base, char* intento, char* resultado) {
    for (int i = 0; i < *tamano_base; i++) {
        int descartar_palabra = 0;
        for (int j = 0; j < 5; j++) {
            if (resultado[j] == 'G') {
                if (base_datos[i].palabra[j] != intento[j]) {
                    descartar_palabra = 1;
                    break;
                }
            } else if (resultado[j] == 'Y') {
                if (base_datos[i].palabra[j] == intento[j] || !contiene_letra(base_datos[i].palabra, intento[j])) {
                    descartar_palabra = 1;
                    break;
                }
            } else if (resultado[j] == 'X') {
                if (contiene_letra(base_datos[i].palabra, intento[j])) {
                    descartar_palabra = 1;
                    break;
                }
            }
        }
        if (descartar_palabra) {
            base_datos[i].descartada = 1;
        }
    }
}

int contar_letras_comunes(char* palabra1, char* palabra2) {
    int contador = 0;
    for (int i = 0; i < 5; i++) {
        if (palabra1[i] == palabra2[i]) {
            contador++;
        }
        for (int j = 0; j < 5; j++) {
            if (palabra1[i] == palabra2[j]) {
                contador++;
            }
        }
    }
    return contador;
}

char* elegir_siguiente_intento(Palabra* base_datos, int tamano_base) {
    int max_letras_comunes = -1;
    int indice_mejor_palabra = -1;

    for (int i = 0; i < tamano_base; i++) {
        if (base_datos[i].descartada) {
            continue;
        }

        int letras_comunes = contar_letras_comunes(base_datos[0].palabra, base_datos[i].palabra);
        if (letras_comunes > max_letras_comunes) {
            max_letras_comunes = letras_comunes;
            indice_mejor_palabra = i;
        } else if (letras_comunes == max_letras_comunes) {
            if (base_datos[i].frecuencia > base_datos[indice_mejor_palabra].frecuencia) {
                indice_mejor_palabra = i;
            } else if (base_datos[i].frecuencia == base_datos[indice_mejor_palabra].frecuencia) {
                if (strcmp(base_datos[i].palabra, base_datos[indice_mejor_palabra].palabra) < 0) {
                    indice_mejor_palabra = i;
                }
            }
        }
    }

    if (indice_mejor_palabra != -1) {
        char* mejor_palabra = (char*)malloc(6 * sizeof(char));
        if (mejor_palabra == NULL) {
            return NULL;
        }
        strcpy(mejor_palabra, base_datos[indice_mejor_palabra].palabra);
        return mejor_palabra;
    } else {
        return NULL;
    }
}

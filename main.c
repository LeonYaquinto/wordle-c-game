#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basedatos.h"
#include "jugable.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Error: Se debe proporcionar una palabra secreta como argumento.\n");
        return 1;
    }

    char* palabra_secreta = argv[1];
    if (strlen(palabra_secreta) != 5) {
        printf("Error: La palabra debe tener exactamente 5 letras. Inténtalo de nuevo.\n");
        return 1;
    }

    Palabra* base_datos;
    int tamano_base;

    base_datos = cargar_base_datos("3.txt", &tamano_base);
    if (base_datos == NULL) {
        return 1;
    }

    printf("Has ingresado la palabra secreta: %s\n", palabra_secreta);

    jugar_wordle(base_datos, tamano_base, palabra_secreta);

    free(base_datos);

    return 0;
}

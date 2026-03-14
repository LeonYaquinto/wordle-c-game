#include "basedatos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INCREMENTO_MEMORIA 10  // Cantidad de palabras que se reservan por incremento


Palabra* cargar_base_datos(const char* nombre_archivo, int* tamano_base) {
    FILE* archivo = fopen(nombre_archivo, "r");
    if (!archivo) {
        printf("Error: No se pudo abrir el archivo %s.\n", nombre_archivo);
        return NULL;
    }

    
    int capacidad = INCREMENTO_MEMORIA;  
    Palabra* base_datos = (Palabra*) malloc(capacidad * sizeof(Palabra));
    if (base_datos == NULL) {
        printf("Error: No se pudo asignar memoria.\n");
        fclose(archivo);
        return NULL;
    }

    int contador = 0;
    char palabra_leida[6];

    
    while (fscanf(archivo, "%5s", palabra_leida) == 1) {
        if (contador >= capacidad) {
            
            capacidad += INCREMENTO_MEMORIA;
            Palabra* nueva_base_datos = (Palabra*) realloc(base_datos, capacidad * sizeof(Palabra));
            if (nueva_base_datos == NULL) {
                printf("Error: No se pudo redimensionar la memoria.\n");
                free(base_datos);
                fclose(archivo);
                return NULL;
            }
            base_datos = nueva_base_datos;
        }

        
        strncpy(base_datos[contador].palabra, palabra_leida, 5);
        base_datos[contador].frecuencia = 1;
        base_datos[contador].descartada = 0;

        contador++;
    }

    fclose(archivo);

    *tamano_base = contador;
    return base_datos;
}

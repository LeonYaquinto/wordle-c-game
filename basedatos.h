#ifndef BASEDATOS_H
#define BASEDATOS_H

typedef struct {
    char palabra[5];
    int frecuencia;
    int descartada; 
} Palabra;

Palabra* cargar_base_datos(const char* nombre_archivo, int* tamano_base);

#endif

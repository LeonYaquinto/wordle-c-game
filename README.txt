Nuestro programa consiste de 3 módulos llamados basedatos, jugable y jugador, junto al main el cual abarca los 3. 
El módulo basedatos se encarga de pasar las palabras del archivo 3.txt a un arreglo de estructuras Palabra. Dicha estructura contiene: la palabra, su frecuencia de uso y una bandera la cual indica si fue descartada de las opciones o no.
El módulo jugable incluye la lógica del juego, esto incluye desde la comparación del intento de la máquina con la palabra ingresada hasta mostrar como se va desarrollando el juego.
El módulo jugador contiene la lógica de la máquina para jugar el juego, como descarta las palabras, como elige la mejor, etc. El tercer criterio para desempatar que elegimos nosotros fue el orden alfabético.
El main es donde se trabaja con el resto de módulos.
Para ejecutar el programa hay que escribir en la consola: gcc main.c basedatos.c jugable.c jugador.c -o juego y luego ./juego (y la palabra a adivinar).
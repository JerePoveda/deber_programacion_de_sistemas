#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usuarios.h"


int generarNumeroFactura() {
    FILE *arch = fopen("ventas.txt", "r");
    if (!arch) {
        return 1;  // si no existe, empezamos en 1
    }

    char linea[200];
    int ultimo = 0;

    while (fgets(linea, sizeof(linea), arch)) {
        char numFactura[20];
        sscanf(linea, "%[^,]", numFactura);
        ultimo = atoi(numFactura);
    }

    fclose(arch);
    return ultimo + 1;
}


void registrarLineaVenta(
    FILE *arch,
    int numFactura,
    char *codigo,
    char *nombre,
    int cantidad,
    double costo,
    double precio,
    char *fecha
){
    double total = precio * cantidad;

    fprintf(arch, "%d,%s,%s,%d,%.2f,%.2f,%s\n",
            numFactura, codigo, nombre, cantidad,
            costo, precio, fecha);
}

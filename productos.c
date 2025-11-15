#include <stdio.h>
#include <string.h>
#include "productos.h"

// Devuelve la posición del producto o -1 si no existe
int buscarProductoPorCodigo(Producto *inv, int invSize, char *codigo) {
    for (int i = 0; i < invSize; i++) {
        if (strcmp(inv[i].codigo, codigo) == 0) {
            return i;
        }
    }
    return -1;
}
void guardarInventario(Producto *inv, int size) {
    FILE *arch = fopen("productos.txt", "w");
    if (!arch) {
        printf("Error al abrir productos.txt para guardar inventario.\n");
        return;
    }

    for (int i = 0; i < size; i++) {
        fprintf(arch, "%s,%s,%d,%.2f,%.2f\n",
                inv[i].codigo,
                inv[i].nombre,
                inv[i].cantidadDisponible,
                inv[i].costo,
                inv[i].precioVenta);
    }

    fclose(arch);
    printf("Inventario guardado correctamente.\n");
}

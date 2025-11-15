    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <stdbool.h>
    #include <time.h>

    #include "usuarios.h"
    #include "productos.h"

    int main() {
        int intentos = 3;
        Usuario user;
        int numUsuarios = 0;
        int invSize = 0;

        Usuario *usuarios = NULL;
        Producto *inventario = NULL;

        char linea[200];


        // CARGAR USUARIOS


        FILE *archU = fopen("vendedores.txt", "r");
        if (!archU) {
            printf("Error al abrir vendedores.txt\n");
            return 1;
        }

        while (fgets(linea, sizeof(linea), archU)) {

            Usuario *temp = realloc(usuarios, (numUsuarios + 1) * sizeof(Usuario));
            if (!temp) return 1;
            usuarios = temp;

            sscanf(linea, "%[^,],%[^,],%[^\n]",
                   usuarios[numUsuarios].usuario,
                   usuarios[numUsuarios].password,
                   usuarios[numUsuarios].nombre);

            numUsuarios++;
        }
        fclose(archU);



        // CARGAR PRODUCTOS


        FILE *archP = fopen("productos.txt", "r");
        if (!archP) {
            printf("Error al abrir productos.txt\n");
            return 1;
        }

        while (fgets(linea, sizeof(linea), archP)) {

            Producto prod;

            sscanf(linea,"%[^,],%[^,],%d,%lf,%lf",
                   prod.codigo,
                   prod.nombre,
                   &prod.cantidadDisponible,
                   &prod.costo,
                   &prod.precioVenta);

            Producto *temp2 = realloc(inventario, (invSize + 1) * sizeof(Producto));
            if (!temp2) return 1;
            inventario = temp2;

            inventario[invSize] = prod;
            invSize++;
        }
        fclose(archP);



        // LOGIN


        bool logeado = false;

        while (intentos > 0 && !logeado) {
            printf("Usuario: ");
            scanf("%s", user.usuario);
            printf("Clave: ");
            scanf("%s", user.password);

            for (int i = 0; i < numUsuarios; i++) {
                if (strcmp(usuarios[i].usuario, user.usuario) == 0 &&
                    strcmp(usuarios[i].password, user.password) == 0) {

                    logeado = true;
                    break;
                }
            }

            if (!logeado) {
                intentos--;
                printf("Datos incorrectos. Intentos restantes: %d\n", intentos);
            }
        }

        if (!logeado) {
            printf("Intentos agotados.\n");
            return 0;
        }


        // MENU PRINCIPAL


        int opcion = 0;

        while (opcion != 3) {

            printf("\n===== MENU =====\n");
            printf("1. Registrar venta\n");
            printf("2. Ver inventario\n");
            printf("3. Salir\n");
            printf("Opcion: ");
            scanf("%d", &opcion);


            // OPCIÓN 1 → REGISTRAR VENTA COMPLETA


            if (opcion == 1) {

                int numFactura = generarNumeroFactura();

                // Fecha del sistema
                char fecha[30];
                time_t t = time(NULL);
                struct tm tm = *localtime(&t);

                sprintf(fecha, "%04d-%02d-%02d",
                    tm.tm_year + 1900,
                    tm.tm_mon + 1,
                    tm.tm_mday);
                printf("\n========== FACTURA # %d ==========\n", numFactura);
                printf("Fecha: %s\n\n", fecha);

                Producto *listaFactura = NULL;
                int *cantidadesFactura = NULL;
                int cantidadLineas = 0;

                int seguir = 1;

                while (seguir == 1) {

                    char cod[50];
                    int cantidad;

                    printf("Código del producto: ");
                    scanf("%s", cod);

                    int pos = buscarProductoPorCodigo(inventario, invSize, cod);

                    if (pos == -1) {
                        printf("Producto no existe.\n");
                        continue;
                    }

                    printf("Nombre: %s\n", inventario[pos].nombre);
                    printf("Stock: %d\n", inventario[pos].cantidadDisponible);

                    printf("Cantidad a vender: ");
                    scanf("%d", &cantidad);

                    if (cantidad > inventario[pos].cantidadDisponible) {
                        printf("Stock insuficiente.\n");
                        continue;
                    }

                    // Guardar datos en la lista temporal
                    listaFactura = realloc(listaFactura, (cantidadLineas + 1) * sizeof(Producto));
                    cantidadesFactura = realloc(cantidadesFactura, (cantidadLineas + 1) * sizeof(int));

                    listaFactura[cantidadLineas] = inventario[pos];
                    cantidadesFactura[cantidadLineas] = cantidad;

                    cantidadLineas++;

                    printf("¿Agregar otro producto? (1=si, 0=no): ");
                    scanf("%d", &seguir);
                }


                // MOSTRAR FACTURA COMPLETA

                printf("\n=========== DETALLE FACTURA ===========\n");

                double totalFactura = 0;

                for (int i = 0; i < cantidadLineas; i++) {

                    double totalLinea = listaFactura[i].precioVenta * cantidadesFactura[i];
                    totalFactura += totalLinea;

                    printf("%s | %s | Cant: %d | Unit: %.2f | Total: %.2f\n",
                           listaFactura[i].codigo,
                           listaFactura[i].nombre,
                           cantidadesFactura[i],
                           listaFactura[i].precioVenta,
                           totalLinea);
                }

                printf("\nTOTAL A PAGAR: %.2f\n", totalFactura);


                // CONFIRMACION FINAL

                int confirmarTodo;
                printf("\n¿Confirmar toda la factura? (1=si, 0=no): ");
                scanf("%d", &confirmarTodo);

                if (confirmarTodo == 1) {

                    FILE *archV = fopen("ventas.txt", "a");
                    if (!archV) {
                        printf("Error al abrir ventas.txt\n");
                        continue;
                    }

                    for (int i = 0; i < cantidadLineas; i++) {

                        registrarLineaVenta(
                            archV,
                            numFactura,
                            listaFactura[i].codigo,
                            listaFactura[i].nombre,
                            cantidadesFactura[i],
                            listaFactura[i].costo,
                            listaFactura[i].precioVenta,
                            fecha
                        );

                        // Descontar inventario
                        int pos = buscarProductoPorCodigo(inventario, invSize, listaFactura[i].codigo);
                        inventario[pos].cantidadDisponible -= cantidadesFactura[i];
                    }

                    fclose(archV);
                    guardarInventario(inventario, invSize);

                    printf("\n FACTURA REGISTRADA CON ÉXITO.\n");
                }
                else {
                    printf("\n FACTURA CANCELADA.\n");
                }

                free(listaFactura);
                free(cantidadesFactura);
            }

             // MOSTRAR INVENTARIO


            else if (opcion == 2) {
                printf("\n--- INVENTARIO ---\n");

                for (int i = 0; i < invSize; i++) {
                    printf("%s | %s | Stock: %d | Precio: %.2f\n",
                           inventario[i].codigo,
                           inventario[i].nombre,
                           inventario[i].cantidadDisponible,
                           inventario[i].precioVenta);
                }
            }


            //  SALIR
            else if (opcion == 3) {
                printf("Saliendo...\n");
            }

            else {
                printf("Opcion invalida\n");
            }
        }

        return 0;
    }

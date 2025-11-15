#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "productos.h"

int cargar_productos(const char *nombre_archivo, Producto **productos, int *n) {
    FILE *f = fopen(nombre_archivo, "r");
    if (!f) {
        printf("No se pudo abrir %s\n", nombre_archivo);
        return 0;
    }

    int capacidad = 20;
    *productos = malloc(capacidad * sizeof(Producto));
    if (!*productos) {
        fclose(f);
        return 0;
    }

    *n = 0;
    char linea[256];
    while (fgets(linea, sizeof(linea), f)) {
        if (*n >= capacidad) {
            capacidad *= 2;
            Producto *tmp = realloc(*productos, capacidad * sizeof(Producto));
            if (!tmp) {
                fclose(f);
                return 0;
            }
            *productos = tmp;
        }
        // Codigo,Nombre,cant,costo,precio
        char *token = strtok(linea, ",\n");
        if (!token) continue;
        strncpy((*productos)[*n].codigo, token, sizeof((*productos)[*n].codigo));

        token = strtok(NULL, ",\n");
        if (!token) continue;
        strncpy((*productos)[*n].nombre, token, sizeof((*productos)[*n].nombre));

        token = strtok(NULL, ",\n");
        if (!token) continue;
        (*productos)[*n].cantidad = atoi(token);

        token = strtok(NULL, ",\n");
        if (!token) continue;
        (*productos)[*n].costo = (float)atof(token);

        token = strtok(NULL, ",\n");
        if (!token) continue;
        (*productos)[*n].precio_venta = (float)atof(token);

        (*n)++;
    }
    fclose(f);
    return 1;
}

Producto *buscar_producto(Producto *productos, int n, const char *codigo) {
    for (int i = 0; i < n; i++) {
        if (strcmp(productos[i].codigo, codigo) == 0)
            return &productos[i];
    }
    return NULL;
}

int guardar_productos(const char *nombre_archivo, Producto *productos, int n) {
    FILE *f = fopen(nombre_archivo, "w");
    if (!f) {
        printf("No se pudo abrir %s para escritura\n", nombre_archivo);
        return 0;
    }
    for (int i = 0; i < n; i++) {
        fprintf(f, "%s,%s,%d,%.2f,%.2f\n",
                productos[i].codigo,
                productos[i].nombre,
                productos[i].cantidad,
                productos[i].costo,
                productos[i].precio_venta);
    }
    fclose(f);
    return 1;
}

int obtener_ultimo_num_factura(const char *nombre_archivo) {
    FILE *f = fopen(nombre_archivo, "r");
    if (!f) {
        // si no existe ventas.txt aún, el último es 0
        return 0;
    }
    char linea[256];
    int ultimo = 0;
    while (fgets(linea, sizeof(linea), f)) {
        // Num_factura es el primer campo
        char *token = strtok(linea, ",\n");
        if (!token) continue;
        int num = atoi(token);
        if (num > ultimo) ultimo = num;
    }
    fclose(f);
    return ultimo;
}

int agregar_ventas(const char *nombre_archivo, Venta *ventas, int n) {
    FILE *f = fopen(nombre_archivo, "a"); // append
    if (!f) {
        printf("No se pudo abrir %s para escritura\n", nombre_archivo);
        return 0;
    }
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d,%s,%s,%d,%.2f,%.2f,%s\n",
                ventas[i].num_factura,
                ventas[i].codigo,
                ventas[i].nombre,
                ventas[i].cantidad_vendida,
                ventas[i].costo,
                ventas[i].precio_venta,
                ventas[i].fecha);
    }
    fclose(f);
    return 1;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usuarios.h"
#include "productos.h"

int main(void) {
    Usuario *usuarios = NULL;
    int nUsuarios = 0;
    if (!cargar_usuarios("vendedores.txt", &usuarios, &nUsuarios)) {
        printf("Error cargando vendedores.txt\n");
        return 1;
    }

    if (!validar_login(usuarios, nUsuarios)) {
        printf("Acceso denegado. Cerrando sistema.\n");
        free(usuarios);
        return 0;
    }

    Producto *productos = NULL;
    int nProd = 0;
    if (!cargar_productos("producto.txt", &productos, &nProd)) {
        printf("Error cargando producto.txt\n");
        free(usuarios);
        return 1;
    }

    int ultimo_fact = obtener_ultimo_num_factura("ventas.txt");
    int num_factura = ultimo_fact + 1;

    char fecha[11];
    printf("Fecha de venta (aaaa-mm-dd): ");
    scanf("%10s", fecha);

    Venta *ventas = NULL;
    int nVentas = 0;
    int capVentas = 5;
    ventas = malloc(capVentas * sizeof(Venta));
    if (!ventas) {
        printf("Sin memoria\n");
        free(usuarios);
        free(productos);
        return 1;
    }

    char continuar = 's';
    while (continuar == 's' || continuar == 'S') {
        char codigo[20];
        int cant;

        printf("\nCodigo de producto: ");
        scanf("%19s", codigo);
        printf("Cantidad a vender: ");
        scanf("%d", &cant);

        Producto *p = buscar_producto(productos, nProd, codigo);
        if (!p) {
            printf("Producto no encontrado\n");
        } else if (cant > p->cantidad) {
            printf("No hay inventario suficiente. Disponible: %d\n", p->cantidad);
        } else {
            if (nVentas >= capVentas) {
                capVentas *= 2;
                Venta *tmp = realloc(ventas, capVentas * sizeof(Venta));
                if (!tmp) {
                    printf("Sin memoria para ventas\n");
                    free(usuarios);
                    free(productos);
                    free(ventas);
                    return 1;
                }
                ventas = tmp;
            }

            ventas[nVentas].num_factura = num_factura;
            strcpy(ventas[nVentas].codigo, p->codigo);
            strcpy(ventas[nVentas].nombre, p->nombre);
            ventas[nVentas].cantidad_vendida = cant;
            ventas[nVentas].costo = p->costo;
            ventas[nVentas].precio_venta = p->precio_venta;
            strcpy(ventas[nVentas].fecha, fecha);
            nVentas++;

            // Actualizar inventario
            p->cantidad -= cant;

            printf("Producto agregado a la factura.\n");
        }

        printf("¿Registrar otro producto? (s/n): ");
        scanf(" %c", &continuar);
    }

    // Mostrar resumen de factura
    printf("\n--------------------------------------\n");
    printf("Factura N° %d - Fecha: %s\n", num_factura, fecha);
    printf("Codigo\tNombre\tCant\tP.Unit\tTotal\n");

    float totalFactura = 0;
    for (int i = 0; i < nVentas; i++) {
        float totalLinea = ventas[i].cantidad_vendida * ventas[i].precio_venta;
        totalFactura += totalLinea;
        printf("%s\t%s\t%d\t%.2f\t%.2f\n",
               ventas[i].codigo,
               ventas[i].nombre,
               ventas[i].cantidad_vendida,
               ventas[i].precio_venta,
               totalLinea);
    }
    printf("TOTAL FACTURA: %.2f\n", totalFactura);
    printf("--------------------------------------\n");

    // Confirmación final
    char confirma;
    printf("¿Confirmar venta y actualizar inventario? (s/n): ");
    scanf(" %c", &confirma);

    if (confirma == 's' || confirma == 'S') {
        if (!guardar_productos("producto.txt", productos, nProd) ||
            !agregar_ventas("ventas.txt", ventas, nVentas)) {
            printf("Error guardando archivos.\n");
        } else {
            printf("Venta registrada correctamente.\n");
        }
    } else {
        printf("Venta cancelada. No se modificó el inventario.\n");
    }

    free(usuarios);
    free(productos);
    free(ventas);
    return 0;
}
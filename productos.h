#ifndef PRODUCTOS_H
#define PRODUCTOS_H

typedef struct {
    char codigo[20];
    char nombre[60];
    int  cantidad;
    float costo;
    float precio_venta;
} Producto;

typedef struct {
    int  num_factura;
    char codigo[20];
    char nombre[60];
    int  cantidad_vendida;
    float costo;
    float precio_venta;
    char fecha[11];   // "aaaa-mm-dd"
} Venta;

int cargar_productos(const char *nombre_archivo, Producto **productos, int *n);
Producto *buscar_producto(Producto *productos, int n, const char *codigo);
int guardar_productos(const char *nombre_archivo, Producto *productos, int n);
int obtener_ultimo_num_factura(const char *nombre_archivo);
int agregar_ventas(const char *nombre_archivo, Venta *ventas, int n);

#endif
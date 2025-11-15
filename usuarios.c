#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usuarios.h"

int cargar_usuarios(const char *nombre_archivo, Usuario **usuarios, int *n) {
    FILE *f = fopen(nombre_archivo, "r");
    if (!f) {
        printf("No se pudo abrir %s\n", nombre_archivo);
        return 0;
    }

    int capacidad = 10;
    *usuarios = malloc(capacidad * sizeof(Usuario));
    if (!*usuarios) {
        fclose(f);
        return 0;
    }

    *n = 0;
    char linea[256];
    while (fgets(linea, sizeof(linea), f)) {
        if (*n >= capacidad) {
            capacidad *= 2;
            Usuario *tmp = realloc(*usuarios, capacidad * sizeof(Usuario));
            if (!tmp) {
                fclose(f);
                return 0;
            }
            *usuarios = tmp;
        }

        // Usuario,clave,Nombre
        char *token = strtok(linea, ",\n");
        if (!token) continue;
        strncpy((*usuarios)[*n].usuario, token, sizeof((*usuarios)[*n].usuario));

        token = strtok(NULL, ",\n");
        if (!token) continue;
        strncpy((*usuarios)[*n].clave, token, sizeof((*usuarios)[*n].clave));

        token = strtok(NULL, ",\n");
        if (!token) continue;
        strncpy((*usuarios)[*n].nombre, token, sizeof((*usuarios)[*n].nombre));

        (*n)++;
    }
    fclose(f);
    return 1;
}

int validar_login(Usuario *usuarios, int n) {
    char user[30], pass[30];
    int intentos = 0;

    while (intentos < 3) {
        printf("Usuario: ");
        scanf("%29s", user);
        printf("Clave: ");
        scanf("%29s", pass);

        for (int i = 0; i < n; i++) {
            if (strcmp(user, usuarios[i].usuario) == 0 &&
                strcmp(pass, usuarios[i].clave) == 0) {
                printf("Bienvenido %s\n", usuarios[i].nombre);
                return 1;
            }
        }
        intentos++;
        printf("Datos incorrectos. Intento %d de 3\n", intentos);
    }
    return 0;   // 0 = fallo
}

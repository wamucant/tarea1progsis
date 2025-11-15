#ifndef USUARIOS_H
#define USUARIOS_H

typedef struct {
    char usuario[30];
    char clave[30];
    char nombre[60];
} Usuario;

int cargar_usuarios(const char *nombre_archivo, Usuario **usuarios, int *n);
int validar_login(Usuario *usuarios, int n);

#endif
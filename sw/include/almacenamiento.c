#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "almacenamiento.h"

int guardarMovimientos(const Movimiento movimientos[], int cantidad,
                       const char *nombreArchivo) {
    FILE *archivo = fopen(nombreArchivo, "w");
    int i;

    if (archivo == NULL) {
        printf("No se pudo abrir el archivo para guardar.\n");
        return 0;
    }

    for (i = 0; i < cantidad; i++) {
        /* Se sustituyen separadores para conservar el formato del archivo. */
        char descripcion[100];
        char categoria[50];
        int j;

        strcpy(descripcion, movimientos[i].descripcion);
        strcpy(categoria, movimientos[i].categoria);

        for (j = 0; descripcion[j] != '\0'; j++)
            if (descripcion[j] == '|') descripcion[j] = '/';
        for (j = 0; categoria[j] != '\0'; j++)
            if (categoria[j] == '|') categoria[j] = '/';

        fprintf(archivo, "%d|%s|%s|%.2f\n",
                movimientos[i].tipo, descripcion, categoria,
                movimientos[i].monto);
    }

    fclose(archivo);
    printf("Movimientos guardados en %s.\n", nombreArchivo);
    return 1;
}

int cargarMovimientos(Movimiento movimientos[], int *cantidad,
                      const char *nombreArchivo) {
    FILE *archivo = fopen(nombreArchivo, "r");
    char linea[256];
    int cargados = 0;

    if (archivo == NULL) {
        printf("No se encontro el archivo %s.\n", nombreArchivo);
        return 0;
    }

    *cantidad = 0;

    while (fgets(linea, sizeof(linea), archivo) != NULL &&
           *cantidad < MAX_MOVIMIENTOS) {
        Movimiento temporal;
        char *p;

        linea[strcspn(linea, "\r\n")] = '\0';

        p = strtok(linea, "|");
        if (p == NULL) continue;
        temporal.tipo = atoi(p);

        p = strtok(NULL, "|");
        if (p == NULL) continue;
        strncpy(temporal.descripcion, p, sizeof(temporal.descripcion) - 1);
        temporal.descripcion[sizeof(temporal.descripcion) - 1] = '\0';

        p = strtok(NULL, "|");
        if (p == NULL) continue;
        strncpy(temporal.categoria, p, sizeof(temporal.categoria) - 1);
        temporal.categoria[sizeof(temporal.categoria) - 1] = '\0';

        p = strtok(NULL, "|");
        if (p == NULL) continue;
        temporal.monto = atof(p);

        if ((temporal.tipo != 1 && temporal.tipo != 2) ||
            temporal.monto <= 0) {
            continue;
        }

        movimientos[*cantidad] = temporal;
        (*cantidad)++;
        cargados++;
    }

    fclose(archivo);
    printf("Se cargaron %d movimientos.\n", cargados);
    return 1;
}

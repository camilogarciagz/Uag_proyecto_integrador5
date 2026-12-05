#include <stdio.h>
#include <string.h>
#include "movimientos.h"

static void limpiarEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* descartar caracteres restantes */
    }
}

static void leerTexto(const char *mensaje, char destino[], int tamano) {
    printf("%s", mensaje);
    if (fgets(destino, tamano, stdin) != NULL) {
        destino[strcspn(destino, "\n")] = '\0';
    } else {
        destino[0] = '\0';
    }
}

void registrarMovimiento(Movimiento movimientos[], int *cantidad) {
    int tipo;
    double monto;

    if (*cantidad >= MAX_MOVIMIENTOS) {
        printf("No se pueden registrar mas movimientos.\n");
        return;
    }

    printf("\nTipo (1 = ingreso, 2 = gasto): ");
    if (scanf("%d", &tipo) != 1 || (tipo != 1 && tipo != 2)) {
        printf("Tipo no valido.\n");
        limpiarEntrada();
        return;
    }
    limpiarEntrada();

    leerTexto("Descripcion: ", movimientos[*cantidad].descripcion,
              sizeof(movimientos[*cantidad].descripcion));
    leerTexto("Categoria: ", movimientos[*cantidad].categoria,
              sizeof(movimientos[*cantidad].categoria));

    printf("Monto: ");
    if (scanf("%lf", &monto) != 1 || monto <= 0) {
        printf("El monto debe ser un numero mayor que cero.\n");
        limpiarEntrada();
        return;
    }
    limpiarEntrada();

    movimientos[*cantidad].tipo = tipo;
    movimientos[*cantidad].monto = monto;
    (*cantidad)++;

    printf("Movimiento registrado correctamente.\n");
}

void mostrarMovimientos(const Movimiento movimientos[], int cantidad) {
    int i;

    if (cantidad == 0) {
        printf("\nNo hay movimientos registrados.\n");
        return;
    }

    printf("\n--- HISTORIAL DE MOVIMIENTOS ---\n");
    for (i = 0; i < cantidad; i++) {
        printf("%d. %s | %s | %s | $%.2f\n",
               i + 1,
               movimientos[i].tipo == 1 ? "Ingreso" : "Gasto",
               movimientos[i].descripcion,
               movimientos[i].categoria,
               movimientos[i].monto);
    }
}

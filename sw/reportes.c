#include <stdio.h>
#include "reportes.h"

void calcularBalance(const Movimiento movimientos[], int cantidad,
                     double *ingresos, double *gastos, double *balance) {
    int i;

    *ingresos = 0.0;
    *gastos = 0.0;

    for (i = 0; i < cantidad; i++) {
        if (movimientos[i].tipo == 1) {
            *ingresos += movimientos[i].monto;
        } else if (movimientos[i].tipo == 2) {
            *gastos += movimientos[i].monto;
        }
    }

    *balance = *ingresos - *gastos;
}

void compararPresupuesto(double gastos, double presupuesto) {
    printf("\n--- COMPARACION DE PRESUPUESTO ---\n");
    printf("Presupuesto: $%.2f\n", presupuesto);
    printf("Gastos:      $%.2f\n", gastos);

    if (gastos > presupuesto) {
        printf("Se ha superado el presupuesto por $%.2f.\n",
               gastos - presupuesto);
    } else {
        printf("Quedan $%.2f disponibles del presupuesto.\n",
               presupuesto - gastos);
    }
}

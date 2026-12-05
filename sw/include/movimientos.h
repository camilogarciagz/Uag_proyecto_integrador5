#ifndef MOVIMIENTOS_H
#define MOVIMIENTOS_H

#define MAX_MOVIMIENTOS 100

typedef struct {
    int tipo; /* 1 = ingreso, 2 = gasto */
    char descripcion[100];
    char categoria[50];
    double monto;
} Movimiento;

void registrarMovimiento(Movimiento movimientos[], int *cantidad);
void mostrarMovimientos(const Movimiento movimientos[], int cantidad);

#endif

#ifndef REPORTES_H
#define REPORTES_H

#include "movimientos.h"

void calcularBalance(const Movimiento movimientos[], int cantidad,
                     double *ingresos, double *gastos, double *balance);
void compararPresupuesto(double gastos, double presupuesto);

#endif

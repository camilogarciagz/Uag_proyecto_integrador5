#ifndef ALMACENAMIENTO_H
#define ALMACENAMIENTO_H

#include "movimientos.h"

int guardarMovimientos(const Movimiento movimientos[], int cantidad,
                       const char *nombreArchivo);
int cargarMovimientos(Movimiento movimientos[], int *cantidad,
                      const char *nombreArchivo);

#endif

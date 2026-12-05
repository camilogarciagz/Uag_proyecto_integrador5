#include <stdio.h>
#include "movimientos.h"
#include "reportes.h"
#include "almacenamiento.h"

int main(void) {
    Movimiento movimientos[MAX_MOVIMIENTOS];
    int cantidad = 0;
    int opcion;

    double ingresos = 0;
    double gastos = 0;
    double balance = 0;
    double presupuesto = 0;

    do {
        printf("\n====================================\n");
        printf("    ANALIZADOR DE GASTOS PERSONALES\n");
        printf("====================================\n");
        printf("1. Registrar ingreso o gasto\n");
        printf("2. Mostrar movimientos\n");
        printf("3. Consultar balance\n");
        printf("4. Configurar presupuesto\n");
        printf("5. Comparar presupuesto\n");
        printf("6. Guardar movimientos\n");
        printf("7. Cargar movimientos\n");
        printf("0. Salir\n");
        printf("------------------------------------\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Error: debe ingresar un numero.\n");

            int c;
            while ((c = getchar()) != '\n' && c != EOF);

            continue;
        }

        switch (opcion) {

            case 1:
                registrarMovimiento(movimientos, &cantidad);
                break;

            case 2:
                mostrarMovimientos(movimientos, cantidad);
                break;

            case 3:
                calcularBalance(
                    movimientos,
                    cantidad,
                    &ingresos,
                    &gastos,
                    &balance
                );

                printf("\n========== BALANCE ==========\n");
                printf("Total de ingresos: %.2f\n", ingresos);
                printf("Total de gastos:   %.2f\n", gastos);
                printf("Balance actual:    %.2f\n", balance);
                break;

            case 4:
                printf("\nIngrese el presupuesto general: ");

                if (scanf("%lf", &presupuesto) != 1 ||
                    presupuesto <= 0) {

                    printf("Error: presupuesto no valido.\n");
                    presupuesto = 0;

                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);

                } else {
                    printf("Presupuesto configurado correctamente.\n");
                }
                break;

            case 5:
                if (presupuesto <= 0) {
                    printf("Primero debe configurar un presupuesto.\n");
                } else {
                    calcularBalance(
                        movimientos,
                        cantidad,
                        &ingresos,
                        &gastos,
                        &balance
                    );

                    compararPresupuesto(gastos, presupuesto);
                }
                break;

            case 6:
                guardarMovimientos(
                    movimientos,
                    cantidad,
                    "movimientos.txt"
                );
                break;

            case 7:
                cargarMovimientos(
                    movimientos,
                    &cantidad,
                    "movimientos.txt"
                );
                break;

            case 0:
                printf("\nGracias por utilizar el sistema.\n");
                break;

            default:
                printf("Opcion incorrecta. Intente nuevamente.\n");
                break;
        }

    } while (opcion != 0);

    return 0;
}

#include <stdio.h>
#include "reactor.h"

#define ID_SENSOR_INICIAL 302
#define CAPACIDAD_INICIAL 4

static void imprimir_error(const int codigo) {
    switch (codigo) {
        case ERR_NULL_POINTER:
            printf("Error: Referencia nula detectada.\n");
            break;
        case ERR_INVALID_RANGE:
            printf("Error: Capacidad invalida o buffer de lecturas lleno.\n");
            break;
        case ERR_NO_MEMORY:
            printf("Error: Memoria insuficiente en el sistema.\n");
            break;
        case ERR_SENSOR_FAULT:
            printf("Error: Falla de sensor (temperatura inferior al cero absoluto).\n");
            break;
        default:
            printf("Error desconocido (codigo %d).\n", codigo);
            break;
    }
}

int main(void) {
    Reactor reactor;
    int opcion = 0;
    int temp = 0;
    int offset = 0;
    int resultado_lectura = 0;

    int estado = crear_reactor(&reactor, ID_SENSOR_INICIAL, CAPACIDAD_INICIAL);
    if (estado != SUCCESS) {
        imprimir_error(estado);
        return 1;
    }

    printf("Sensor %d inicializado correctamente (Capacidad: %d).\n", reactor.id_sensor, reactor.capacidad_maxima);

    do {
        printf("\n=== REACTOR %d (Lecturas: %d/%d) ===\n", reactor.id_sensor, reactor.cantidad_lecturas, reactor.capacidad_maxima);
        printf("1. Registrar Lectura Directa\n");
        printf("2. Registrar Lectura Calibrada\n");
        printf("3. Evaluar Estabilidad Termica\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        
        if (scanf("%d", &opcion) != 1) {
            while (getchar() != '\n');
            printf("Entrada invalida. Ingrese un numero.\n");
            opcion = -1;
            continue;
        }

        switch (opcion) {
            case 1:
                printf("Ingrese temperatura (C): ");
                scanf("%d", &temp);
                estado = registrar_lectura_directa(&reactor, temp, &resultado_lectura);
                if (estado == SUCCESS) {
                    printf("Exito: Lectura directa guardada (%d C).\n", resultado_lectura);
                } else {
                    imprimir_error(estado);
                }
                break;

            case 2:
                printf("Ingrese temperatura cruda (C): ");
                scanf("%d", &temp);
                printf("Ingrese offset calibracion: ");
                scanf("%d", &offset);
                estado = registrar_lectura_calibrada(&reactor, temp, offset, &resultado_lectura);
                if (estado == SUCCESS) {
                    printf("Exito: Lectura calibrada guardada (%d C).\n", resultado_lectura);
                } else {
                    imprimir_error(estado);
                }
                break;

            case 3:
                printf("Ingrese temperatura a evaluar (C): ");
                scanf("%d", &temp);
                estado = evaluar_estabilidad_termica(temp);
                if (estado == 1) {
                    printf("Estado [1]: Operacion termica OPTIMA.\n");
                } else if (estado == 0) {
                    printf("Estado [0]: ALERTA TERMICA (fuera de rango seguro).\n");
                } else {
                    printf("Estado [-1]: FALLA DE SENSOR (dato fisicamente imposible).\n");
                }
                break;

            case 0:
                printf("Liberando recursos y cerrando sistema...\n");
                break;

            default:
                printf("Opcion invalida.\n");
                break;
        }
    } while (opcion != 0);

    destruir_reactor(&reactor);
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define TOTAL_PEDIDOS 20

int main(void) {
    int pedidos[TOTAL_PEDIDOS];
    int tuberia[2];
    pid_t estacion1, estacion2;
    int i;

    // Solicitar 20 pedidos al usuario
    printf("=== BODEGA DE DISTRIBUCION DE CAMISAS ===\n");
    printf("Ingrese 20 cantidades de camisas entre 1 y 100:\n");

    for (i = 0; i < TOTAL_PEDIDOS; i++) {
        do {
            printf("Pedido %d: ", i + 1);
            scanf("%d", &pedidos[i]);
            if (pedidos[i] < 1 || pedidos[i] > 100) {
                printf("  Valor invalido. Ingrese un valor entre 1 y 100.\n");
            }
        } while (pedidos[i] < 1 || pedidos[i] > 100);
    }

    printf("\nTodos los registros completados.\n");
    printf("Colocando pedidos en la banda transportadora...\n\n");

    // Crear tuberia esto seria la banda transportadora
    if (pipe(tuberia) == -1) {
        perror("Error al crear tuberia");
        exit(EXIT_FAILURE);
    }

    // Crear estacion 1
    estacion1 = fork();
    if (estacion1 < 0) {
        perror("Error al crear estacion 1");
        exit(EXIT_FAILURE);
    }

    if (estacion1 == 0) {
        // estacion 1
        close(tuberia[1]); // aca cerramos el extremo de escritura de la tuberia

        int pedidos_procesados = 0;
        int total_unidades = 0;
        int unidades;

        while (read(tuberia[0], &unidades, sizeof(int)) > 0) {
            pedidos_procesados++;
            total_unidades += unidades;
            printf("[Estacion 1] Procesando pedido: %d camisas\n", unidades);
        }

        close(tuberia[0]);

        printf("\n--- REPORTE ESTACION 1 ---\n");
        printf("Pedidos procesados: %d\n", pedidos_procesados);
        printf("Total unidades despachadas: %d camisas\n", total_unidades);

        exit(0);
    }

    // Crear estacion 2
    estacion2 = fork();
    if (estacion2 < 0) {
        perror("Error al crear estacion 2");
        exit(EXIT_FAILURE);
    }

    if (estacion2 == 0) {
        // estacion 2
        close(tuberia[1]); 

        int pedidos_procesados = 0;
        int total_unidades = 0;
        int unidades;

        while (read(tuberia[0], &unidades, sizeof(int)) > 0) {
            pedidos_procesados++;
            total_unidades += unidades;
            printf("[Estacion 2] Procesando pedido: %d camisas\n", unidades);
        }

        close(tuberia[0]);

        printf("\n--- REPORTE ESTACION 2 ---\n");
        printf("Pedidos procesados: %d\n", pedidos_procesados);
        printf("Total unidades despachadas: %d camisas\n", total_unidades);

        exit(0);
    }

    // proceso padre
    close(tuberia[0]);

    // enviar todos los pedidos a la banda transportadora
    for (i = 0; i < TOTAL_PEDIDOS; i++) {
        write(tuberia[1], &pedidos[i], sizeof(int));
    }

    close(tuberia[1]);

    // aca esperamos a que ambos procesos hijos terminen
    wait(NULL);
    wait(NULL);

    printf("\n=== FIN DEL TURNO ===\n");

    return 0;
}

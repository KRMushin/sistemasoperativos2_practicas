#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

void invertir_cadena(char *original, char *invertida, int len) {
    int i;
    for (i = 0; i < len; i++) {
        invertida[i] = original[len - 1 - i];
    }
    invertida[len] = '\0';
}

int main(void) {
    int pipe_hijo[2];
    int pipe_padre[2];
    pid_t pid;
    char buffer[256];
    char respuesta[512];
    int tarjeta;
    char opcion;

    // creacion de pipes
    if (pipe(pipe_hijo) == -1 || pipe(pipe_padre) == -1) {
        perror("Error al crear pipes");
        exit(EXIT_FAILURE);
    }

    pid = fork();

    if (pid < 0) {
        perror("Error al crear proceso hijo");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // proceso hijo
        close(pipe_hijo[1]);
        close(pipe_padre[0]);

        /* verificacion de canal */
        int bytes = read(pipe_hijo[0], buffer, sizeof(buffer) - 1);
        if (bytes > 0) {
            buffer[bytes] = '\0';

            if (strcmp(buffer, "__PAGO__") != 0) {
                char invertida[256];
                int len = strlen(buffer);
                invertir_cadena(buffer, invertida, len);
                sprintf(respuesta, "Canal activo. Cadena invertida: %s", invertida);
                write(pipe_padre[1], respuesta, strlen(respuesta) + 1);
                bytes = read(pipe_hijo[0], buffer, sizeof(buffer) - 1);
            }
        }

        /* Pago */
        bytes = read(pipe_hijo[0], buffer, sizeof(buffer) - 1);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            tarjeta = atoi(buffer);

            if (tarjeta % 2 == 0) {
                write(pipe_padre[1], "PAGO_APROBADO", 14);
            } else {
                write(pipe_padre[1], "PAGO_RECHAZADO", 15);
            }
        }

        close(pipe_hijo[0]);
        close(pipe_padre[1]);
        exit(0);

    } else {
        // proceso padre
        close(pipe_hijo[0]);
        close(pipe_padre[1]);

        printf("=== SISTEMA DE PAGO EN LINEA ===\n");
        printf("Desea verificar el canal? (s/n): ");
        scanf(" %c", &opcion);

        if (opcion == 's' || opcion == 'S') {
            printf("Escriba cualquier palabra para verificar: ");
            scanf("%s", buffer);

            write(pipe_hijo[1], buffer, strlen(buffer) + 1);

            read(pipe_padre[0], respuesta, sizeof(respuesta));
            printf("[HIJO] %s\n", respuesta);

            write(pipe_hijo[1], "__FIN_VERIF__", 14);
        } else {
            write(pipe_hijo[1], "__PAGO__", 9);
        }

        // pago
        printf("\n--- FASE DE PAGO ---\n");
        do {
            printf("Ingrese su numero de tarjeta (1000-9999): ");
            scanf("%d", &tarjeta);
            if (tarjeta < 1000 || tarjeta > 9999) {
                printf("Numero invalido. Intente de nuevo.\n");
            }
        } while (tarjeta < 1000 || tarjeta > 9999);

        sprintf(buffer, "%d", tarjeta);
        write(pipe_hijo[1], buffer, strlen(buffer) + 1);

        read(pipe_padre[0], respuesta, sizeof(respuesta));
        printf("\n[RESULTADO] %s\n", respuesta);

        wait(NULL);

        close(pipe_hijo[1]);
        close(pipe_padre[0]);
    }

    return 0;
}

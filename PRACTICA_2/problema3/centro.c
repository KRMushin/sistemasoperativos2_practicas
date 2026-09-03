#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define FIFO_PATH "/tmp/pagos_fifo"
#define MAX_BUFFER 256

int main(void) {
    int fd;
    char buffer[MAX_BUFFER];
    int total_pagos = 0;
    int monto;
    time_t ahora;
    struct tm *tiempo_info;

    // crear la FIFO si no existe
    if (mkfifo(FIFO_PATH, 0666) == -1) {
        perror("Error al crear FIFO (puede que ya exista)");
    }

    printf("CENTRO DE OPERACIONES\n");
    printf("Esperando reportes de sucursales...\n\n");

    // abrir FIFO en modo lectura
    fd = open(FIFO_PATH, O_RDONLY);
    if (fd == -1) {
        perror("Error al abrir FIFO");
        exit(EXIT_FAILURE);
    }

    // leer reportes de sucursales
    while (1) {
        memset(buffer, 0, MAX_BUFFER);
        int bytes = read(fd, buffer, MAX_BUFFER - 1);

        if (bytes <= 0) {
            // no hay mas datos esperar un momento
            usleep(100000);
            continue;
        }

        buffer[bytes] = '\0';

        // verificar si es el mensaje de cierre
        if (strncmp(buffer, "cerrar", 6) == 0) {
            // obtener hora actual
            ahora = time(NULL);
            tiempo_info = localtime(&ahora);

            printf("[%02d:%02d:%02d] Mensaje de cierre recibido.\n",
                   tiempo_info->tm_hour, tiempo_info->tm_min, tiempo_info->tm_sec);
            break;
        }

        // parsear monto del reporte
        monto = atoi(buffer);

        // obtener hora actual
        ahora = time(NULL);
        tiempo_info = localtime(&ahora);

        total_pagos += monto;

        printf("[%02d:%02d:%02d] Reporte recibido: Q%d | Total acumulado: Q%d\n",
               tiempo_info->tm_hour, tiempo_info->tm_min, tiempo_info->tm_sec,
               monto, total_pagos);
    }

    // generar resumen final
    printf("\nRESUMEN DEL DIA\n");
    printf("Total de pagos procesados: $%d\n", total_pagos);
    printf("Centro de operaciones cerrado.\n");

    close(fd);

    // eliminar la FIFO
    unlink(FIFO_PATH);

    return 0;
}

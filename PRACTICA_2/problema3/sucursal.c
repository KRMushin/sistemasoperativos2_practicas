#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define FIFO_PATH "/tmp/pagos_fifo"
#define MAX_BUFFER 256

int main(void) {
    int fd;
    char buffer[MAX_BUFFER];
    int monto;
    char opcion;

    // esperar a que la FIFO este disponible
    while (access(FIFO_PATH, F_OK) == -1) {
        printf("Esperando que el centro de operaciones este listo...\n");
        sleep(1);
    }

    // abrir FIFO en modo escritura
    fd = open(FIFO_PATH, O_WRONLY);
    if (fd == -1) {
        perror("Error al abrir FIFO");
        exit(EXIT_FAILURE);
    }

    printf("SUCURSAL - ENVIO DE REPORTES\n");
    printf("Conectado al centro de operaciones.\n\n");

    do {
        printf("Ingrese el monto total de pagos procesados: Q");
        scanf("%d", &monto);

        // enviar reporte al centro
        sprintf(buffer, "%d", monto);
        write(fd, buffer, strlen(buffer) + 1);
        printf("  Reporte enviado: Q%d\n\n", monto);

        printf("Desea enviar otro reporte? (s/n): ");
        scanf(" %c", &opcion);

    } while (opcion == 's' || opcion == 'S');

    // enviar mensaje de cierre
    printf("\nEnviando senal de cierre al centro...\n");
    write(fd, "cerrar", 7);

    printf("Sucursal desconectada.\n");

    close(fd);

    return 0;
}

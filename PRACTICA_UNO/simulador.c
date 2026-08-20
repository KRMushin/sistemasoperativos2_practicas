#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESOS 50

typedef struct {
    char nombre[10];
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
    int rt;
    int completado;
} Proceso;

typedef struct {
    char nombre[10];
    int inicio;
    int fin;
} BloqueGantt;

BloqueGantt gantt[MAX_PROCESOS];
int numBloques = 0;

int leerEntero(const char *mensaje, int minimo) {
    int valor;
    int lectura;
    while (1) {
        printf("%s", mensaje);
        lectura = scanf("%d", &valor);
        if (lectura != 1) {
            printf("  [ERROR] Debe ingresar un numero entero valido.\n");
            while (getchar() != '\n');
            continue;
        }
        if (valor < minimo) {
            printf("  [ERROR] El valor debe ser mayor o igual a %d.\n", minimo);
            continue;
        }
        return valor;
    }
}

void leerTexto(const char *mensaje, char *destino, int tam) {
    printf("%s", mensaje);
    scanf("%9s", destino);
}

void leerProcesos(Proceso p[], int n) {
    for (int i = 0; i < n; i++) {
        printf("\n--- Datos del proceso %d ---\n", i + 1);
        leerTexto("Nombre (ej. P1): ", p[i].nombre, sizeof(p[i].nombre));
        p[i].at = leerEntero("Tiempo de llegada (AT): ", 0);
        p[i].bt = leerEntero("Tiempo de rafaga  (BT): ", 1);
        p[i].completado = 0;
    }
}

void ordenarPorLlegada(Proceso p[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (p[j].at > p[j + 1].at) {
                Proceso tmp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = tmp;
            }
}

void agregarBloque(const char *nombre, int inicio, int fin) {
    strcpy(gantt[numBloques].nombre, nombre);
    gantt[numBloques].inicio = inicio;
    gantt[numBloques].fin = fin;
    numBloques++;
}

void simularFCFS(Proceso p[], int n) {
    ordenarPorLlegada(p, n);
    int tiempoActual = 0;

    for (int i = 0; i < n; i++) {
        if (tiempoActual < p[i].at)
            tiempoActual = p[i].at;

        int inicio = tiempoActual;
        p[i].rt = inicio - p[i].at;

        tiempoActual += p[i].bt;
        p[i].ct  = tiempoActual;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt  = p[i].tat - p[i].bt;

        agregarBloque(p[i].nombre, inicio, tiempoActual);
    }
}

void simularSJF(Proceso p[], int n) {
    int completados = 0;
    int tiempoActual = 0;

    while (completados < n) {
        int idx = -1;
        int mejorBT = 1 << 30;

        for (int i = 0; i < n; i++) {
            if (!p[i].completado && p[i].at <= tiempoActual) {
                if (p[i].bt < mejorBT) {
                    mejorBT = p[i].bt;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            int siguienteAT = 1 << 30;
            for (int i = 0; i < n; i++)
                if (!p[i].completado && p[i].at < siguienteAT)
                    siguienteAT = p[i].at;
            tiempoActual = siguienteAT;
            continue;
        }

        int inicio = tiempoActual;
        p[idx].rt = inicio - p[idx].at;

        tiempoActual += p[idx].bt;
        p[idx].ct  = tiempoActual;
        p[idx].tat = p[idx].ct - p[idx].at;
        p[idx].wt  = p[idx].tat - p[idx].bt;
        p[idx].completado = 1;
        completados++;

        agregarBloque(p[idx].nombre, inicio, tiempoActual);
    }
}

void imprimirGantt(void) {
    printf("\nDiagrama de Gantt:\n ");
    for (int i = 0; i < numBloques; i++) printf("------- ");
    printf("\n|");
    for (int i = 0; i < numBloques; i++) printf(" %-5s |", gantt[i].nombre);
    printf("\n%d", gantt[0].inicio);
    for (int i = 0; i < numBloques; i++) printf("       %d", gantt[i].fin);
    printf("\n");
}

void imprimirResultados(Proceso p[], int n) {
    double sumaWT = 0, sumaTAT = 0;

    printf("\n%-8s %-4s %-4s %-4s %-4s %-4s %-4s\n",
           "Proceso", "AT", "BT", "CT", "TAT", "WT", "RT");
    printf("---------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-8s %-4d %-4d %-4d %-4d %-4d %-4d\n",
               p[i].nombre, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt, p[i].rt);
        sumaWT  += p[i].wt;
        sumaTAT += p[i].tat;
    }

    printf("---------------------------------------------\n");
    printf("Tiempo de espera promedio  (WT) : %.2f\n", sumaWT / n);
    printf("Tiempo de retorno promedio (TAT): %.2f\n", sumaTAT / n);
}

int main(void) {
    int opcion;

    do {
        printf("\n============================================\n");
        printf(" SIMULADOR DE PLANIFICACION DE PROCESOS\n");
        printf("============================================\n");
        printf("1. FCFS (First Come First Served)\n");
        printf("2. SJF  (Shortest Job First - no apropiativo)\n");
        printf("3. Salir\n");

        opcion = leerEntero("Seleccione una opcion: ", 1);

        if (opcion == 3) {
            printf("Saliendo del programa...\n");
            break;
        }
        if (opcion != 1 && opcion != 2) {
            printf("  [ERROR] Opcion invalida. Debe elegir 1, 2 o 3.\n");
            continue;
        }

        int n = leerEntero("\nIngrese el numero de procesos: ", 1);
        if (n > MAX_PROCESOS) {
            printf("  [ERROR] El maximo de procesos permitido es %d.\n", MAX_PROCESOS);
            continue;
        }

        Proceso procesos[MAX_PROCESOS];
        leerProcesos(procesos, n);
        numBloques = 0;

        if (opcion == 1) {
            simularFCFS(procesos, n);
            printf("\n*** Resultados obtenidos con FCFS ***\n");
        } else {
            simularSJF(procesos, n);
            printf("\n*** Resultados obtenidos con SJF ***\n");
        }

        imprimirGantt();
        imprimirResultados(procesos, n);

    } while (1);

    return 0;
}

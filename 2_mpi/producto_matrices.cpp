// Producto de dos matrices densas con reparto estático de las filas de A.
// Mide speedup y eficiencia frente a la versión secuencial.

#include <mpi.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>

#define MASTER 0

using namespace std;

int main(int argc, char **argv) {

    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Status status;

    // El tamaño de las matrices (cuadradas) se pasa al ejecutar: ./producto_matrices.bin 960
    // tiene que ser divisible por la cantidad de procesos
    int NRA = atoi(argv[1]);  // Número de filas de A
    int NCA = NRA;            // Número de columnas de A y filas de B
    int NCB = NRA;            // Número de columnas de B

    int repeticiones = 2;

    // Inicialización de las matrices
    double *A = (double *)malloc(NRA * NCA * sizeof(double));
    double *B = (double *)malloc(NCA * NCB * sizeof(double));
    double *C = (double *)malloc(NRA * NCB * sizeof(double));

    // Inicialización de las matrices A y B
    if (rank == MASTER) {
        for (int i = 0; i < NRA * NCA; i++) {
            A[i] = i;
        }
        for (int i = 0; i < NCA * NCB; i++) {
            B[i] = i;
        }
    }

    //Porcion secuencial: el MASTER solo hace el producto completo
    double inicio_secuencial, fin_secuencial, tiempo_secuencial;
    if(rank == MASTER) {
        inicio_secuencial = MPI_Wtime();
        for (int r = 0; r < repeticiones; r++) {
        // Multiplicación de las matrices A y B
            for (int i = 0; i < NRA; i++)
            {
                for (int j = 0; j < NCB; j++)
                {
                    C[i * NCB + j] = 0.0;
                    for (int k = 0; k < NCA; k++)
                    {
                        C[i * NCB + j] += A[i * NCA + k] * B[k * NCB + j];
                    }
                }
            }
        }
        fin_secuencial = MPI_Wtime();
        tiempo_secuencial = fin_secuencial - inicio_secuencial;
        printf("Procesos: %d  Tamaño: %d\n", size, NRA);
        printf("Tiempo secuencial: %f segundos\n", tiempo_secuencial);
    }

    double *local_A = (double *)malloc(NRA * NCA / size * sizeof(double));

    // Porción paralela (incluye el envío de A y B, el cálculo y la recolección de C)
    double inicio_paralelo, fin_paralelo, tiempo_paralelo;
    MPI_Barrier(MPI_COMM_WORLD);
    if(rank == MASTER) {
        inicio_paralelo = MPI_Wtime();
    }
    for (int r = 0; r < repeticiones; r++) {
        // Envío de las matrices A y B a todos los procesos
        if (rank == MASTER) {
            for (int i = 1; i < size; i++) {
                MPI_Send(B, NCA * NCB, MPI_DOUBLE, i, 0, MPI_COMM_WORLD);
                MPI_Send(A + i * NRA * NCA / size, NRA * NCA / size, MPI_DOUBLE, i, 1, MPI_COMM_WORLD);
            }
            for (int i = 0; i < NRA * NCA / size; i++) {
                local_A[i] = A[i];  // la porción del maestro es el comienzo de A
            }
        } else {
            MPI_Recv(B, NCA * NCB, MPI_DOUBLE, MASTER, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            MPI_Recv(local_A, NRA * NCA / size, MPI_DOUBLE, MASTER, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }

        double *local_C = (double *)malloc(NRA * NCB / size * sizeof(double));
        for (int i = 0; i < NRA / size; i++) {
            for (int j = 0; j < NCB; j++) {
                local_C[i * NCB + j] = 0.0;
                for (int k = 0; k < NCA; k++) {
                    local_C[i * NCB + j] += local_A[i * NCA + k] * B[k * NCB + j];
                }
            }
        }
        if (rank == MASTER) {
            for (int i = 0; i < NRA / size; i++) {
                for (int j = 0; j < NCB; j++) {
                    C[i * NCB + j] = local_C[i * NCB + j];
                }
            }
            for (int i = 1; i < size; i++) {
                MPI_Recv(C + i * NRA * NCB / size, NRA * NCB / size, MPI_DOUBLE, i, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            }
        } else {
            MPI_Send(local_C, NRA * NCB / size, MPI_DOUBLE, MASTER, 2, MPI_COMM_WORLD);
        }

        // Liberar `local_C` al final de cada iteración
        free(local_C);
        local_C = NULL;  // Evitar que se use después de liberarlo
    }

    MPI_Barrier(MPI_COMM_WORLD);
    if(rank == MASTER) {
        fin_paralelo = MPI_Wtime();
        tiempo_paralelo = fin_paralelo - inicio_paralelo;
        printf("Tiempo paralelo: %f segundos\n", tiempo_paralelo);
    }
    //-----------------------------------------------------------------------------
    // Cálculo de speedup y eficiencia
    if (rank == MASTER) {
        double speedup = tiempo_secuencial / tiempo_paralelo;
        double eficiencia = speedup / size;
        printf("Speedup: %f\n", speedup);
        printf("Eficiencia: %f\n", eficiencia);
    }
    // Liberación de memoria
    free(A);
    free(B);
    free(C);
    free(local_A);

    MPI_Finalize();
    return 0;
}

// Busca el valor máximo y el proceso que lo tiene, con una reducción en árbol.

#include <mpi.h>
#include <stdio.h>
#include <iostream>

using namespace std;

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int size, rank;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Cada proceso tiene su propio dato 'a'
    float a = 1.1 + rank * 0.02;  // datos de ejemplo

    // Imprimir el valor de 'a' para cada rank
    printf("Proceso %d tiene el valor de a: %.2f\n", rank, a);

    MPI_Barrier(MPI_COMM_WORLD);

    float valor_max = a;
    int proceso_max = rank;

    for (int i = 1; i < size; i *= 2) {
        if (rank % (2 * i) == 0) {
            // Verifico si el proceso par está dentro del rango
            if (rank + i < size) {
                float data_recibido;
                int proceso_recibido;

                // Recibo tanto el valor como el identificador del proceso
                MPI_Recv(&data_recibido, 1, MPI_FLOAT, rank + i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                MPI_Recv(&proceso_recibido, 1, MPI_INT, rank + i, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

                // Actualizo si el valor recibido es mayor
                if (data_recibido > valor_max) {
                    valor_max = data_recibido;
                    proceso_max = proceso_recibido;
                }
            }
        } else if (rank % i == 0) {
            // Envío el valor y el identificador del proceso
            MPI_Send(&valor_max, 1, MPI_FLOAT, rank - i, 0, MPI_COMM_WORLD);
            MPI_Send(&proceso_max, 1, MPI_INT, rank - i, 1, MPI_COMM_WORLD);
            break;  // Sale del bucle después de enviar
        }
    }

    MPI_Barrier(MPI_COMM_WORLD);

    // Proceso raíz muestra el resultado final
    if (rank == 0) {
        printf("El dato máximo es %.2f y se encuentra en el proceso %d\n", valor_max, proceso_max);
    }

    MPI_Finalize();
    return 0;
}

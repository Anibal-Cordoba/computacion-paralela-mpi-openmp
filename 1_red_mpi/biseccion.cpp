// Ancho de banda de bisección: la mitad de los procesos envía 500 MiB
// a la otra mitad al mismo tiempo, con 2, 4, 6... procesos.

#include <stdio.h>
#include <mpi.h>
#include <iostream>
#include <vector>

using namespace std;

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int size, rank;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Status status;

    // mensaje:
    const int message_size = 500*1024*1024;
    vector<char> message(message_size,'a');

    // vector que recibe:
    vector<char> recibe(message_size);

    double start_time, end_time;
    double sumatoria;
    int repes = 10;

    for (int i = 0; i < repes; i++)
    {
        int medio;
        int proce_en_uso = 2;

        /* Implemento un ciclo hasta que una variable sea menor o igual al
        número de procesos */
        while (proce_en_uso <= size)
        {
            // Calcula la mitad
            medio = proce_en_uso/2;
            MPI_Barrier(MPI_COMM_WORLD);

            start_time = MPI_Wtime();
            for(int r = 0; r<repes;r++){
                if (rank <= proce_en_uso-1)
                {
                    // Si es menor a la mitad envía y si no recibe.
                    if(rank <= medio-1)
                    {
                        MPI_Send(message.data(), message_size, MPI_CHAR, proce_en_uso-rank-1, 0, MPI_COMM_WORLD);
                    }
                    else
                    {
                        MPI_Recv(recibe.data(), message_size, MPI_CHAR, proce_en_uso-rank-1, 0, MPI_COMM_WORLD, &status);
                    }
                }
            }
            MPI_Barrier(MPI_COMM_WORLD);
            end_time = MPI_Wtime();

            if(rank == 0)
            {
                sumatoria = (end_time - start_time) / repes;
                printf("%d,%f\n", proce_en_uso, sumatoria);
            }
            proce_en_uso += 2;
        }
    }

    MPI_Finalize();
    return 0;
}

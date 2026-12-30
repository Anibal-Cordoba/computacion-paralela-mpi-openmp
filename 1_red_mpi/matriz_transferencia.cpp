// Tiempo de envío de 500 MiB entre cada par de procesos.

#include <mpi.h>
#include <iostream>
#include <vector>

using namespace std;

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int world_size, world_rank;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);

    // Tamaño del mensaje en bytes (500 MiB = 500*1024*1024 bytes)
    const int message_size = 500 * 1024 * 1024;

    // Crear un vector de chars de 500 MiB
    vector<char> message(message_size, 'a');  // Llenamos con el caracter 'a'

    // defino la matriz
    vector<vector<double>> transfer_matrix(world_size, vector<double>(world_size, 0.0));

    double start_time, end_time;
    
    int repes = 10; // Repetir la transferencia varias veces para medir mejor el tiempo

    for (int i = 0; i < world_size; ++i) {
        for (int j = 0; j < world_size; ++j) {
            if (i != j) {
                MPI_Barrier(MPI_COMM_WORLD);  // Sincronizar antes de medir el tiempo
                start_time=MPI_Wtime();
                
                for(int o = 0; o<repes;o++){
                if (world_rank == i) {
                    // Procesador i envía un mensaje de 500 MiB al procesador j
                
                    MPI_Send(message.data(), message_size, MPI_CHAR, j, 0, MPI_COMM_WORLD);
                    
                } else if (world_rank == j) {
                    // Procesador j recibe un mensaje de 500 MiB del procesador i
                    MPI_Recv(message.data(), message_size, MPI_CHAR, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                }

                MPI_Barrier(MPI_COMM_WORLD);// Sincronizar después de la transferencia
                }
                end_time = MPI_Wtime();
                transfer_matrix[i][j] = (end_time - start_time)/repes;
            }
        }
    }

    // Solo el procesador 0 imprime la matriz de transferencia
    if (world_rank == 0) {
        cout << "Matriz de transferencia (tiempos en segundos):\n";
        for (int i = 0; i < world_size; ++i) {
            for (int j = 0; j < world_size; ++j) {
                cout << transfer_matrix[i][j] << " ";
            }
            cout << endl;
        }
    }

    MPI_Finalize();
    return 0;
}


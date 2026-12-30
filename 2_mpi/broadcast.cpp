// Broadcast de 500 MiB hecho con send/receive (secuencial y en árbol),
// comparado con MPI_Bcast.

#include <mpi.h>
#include <iostream>
#include <stdio.h>
#include <vector>

using namespace std;

int mybcast_sec(void *data, int tamano, MPI_Datatype tipoDato, int raiz, MPI_Comm comm)
{
    int rank, size;
    MPI_Comm_rank(comm, &rank);
    MPI_Comm_size(comm, &size);
    MPI_Status status;

    if (rank == raiz) {
        // El proceso de origen envía el mensaje a los demás procesos.
        for (int i = 0; i < size; i++) {
            if (i != raiz) {
                MPI_Send(data, tamano, tipoDato, i, 0, comm);
            }
        }
    } else {
        // Los demás procesos reciben el mensaje desde el proceso de origen
        MPI_Recv(data, tamano, tipoDato, raiz, 0, comm, MPI_STATUS_IGNORE);
    }
    return MPI_SUCCESS;  // mismo tipo de retorno que MPI_Bcast
}

int mybcast_arbol(void *data, int tamano, MPI_Datatype tipoDeDato, int raiz, MPI_Comm comunicador)
{
    int rank, size;
    MPI_Status status;

    MPI_Comm_rank(comunicador, &rank);
    MPI_Comm_size(comunicador, &size);

    // posición del proceso contando desde la raíz (la raíz queda en 0),
    // así el árbol funciona con cualquier proceso de origen
    int rel = (rank - raiz + size) % size;

    int lim1 = 0;
    int lim2 = size;

    while (true) {
        int medio = (lim1 + lim2) / 2;

        if (rel == lim1 && lim1 != medio)
        {
            // El proceso en limite1 envía el mensaje al proceso en "medio"
            MPI_Send(data, tamano, tipoDeDato, (medio + raiz) % size, 0, comunicador);
        } else if (rel == medio) {
            // El proceso en "medio" recibe el mensaje desde el proceso en limite1(superior)
            MPI_Recv(data, tamano, tipoDeDato, (lim1 + raiz) % size, 0, comunicador, &status);
        }

        // cambio el rango de búsqueda
        if (rel < medio) {
            lim2 = medio;
        } else {
            lim1 = medio;
        }

        // Condición de salida: cuando la diferencia es de un proceso
        if ((lim2 - lim1) == 1) {
            break;
        }
    }
    return MPI_SUCCESS;  // mismo tipo de retorno que MPI_Bcast
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int size, rank;
    double inicio, fin;
    int repes = 10;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Tamaño del mensaje en bytes (500 MiB)
    const int tamano_mensaje = 500 * 1024 * 1024;

    // Crear un vector de chars de 500 MiB
    vector<char> mensaje(tamano_mensaje, 'a');  // Llenamos con el caracter 'a'

    if (rank == 0) {
        printf("Procesos: %d\n", size);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    if (rank==0)
    {
      inicio = MPI_Wtime(); //mido el tiempo que demora el proceso 0, en realizar todo
    }
    for (int r = 0; r < repes; r++)
    {
      mybcast_sec(&mensaje[0], tamano_mensaje, MPI_CHAR, 0, MPI_COMM_WORLD);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    if (rank==0)
    {
      fin = MPI_Wtime();
      printf("Tiempo secuencial: %f\n", (fin-inicio)/repes);
    }


    // ---------arbol--------
    MPI_Barrier(MPI_COMM_WORLD);
    if (rank==0)
    {
      inicio = MPI_Wtime(); //mido el tiempo que demora el proceso 0, en realizar todo pero ahora hago la versión de arbol
    }
    for (int r = 0; r < repes; r++)
    {
      mybcast_arbol(&mensaje[0], tamano_mensaje, MPI_CHAR, 0, MPI_COMM_WORLD);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    if (rank==0)
    {
      fin = MPI_Wtime();
      printf("Tiempo arbol: %f\n", (fin-inicio)/repes);
    }

    // comparar con broadcast
    MPI_Barrier(MPI_COMM_WORLD);
    if (rank==0)
    {
      inicio = MPI_Wtime(); //mido el tiempo que demora el proceso 0, en realizar todo pero ahora con MPI_Bcast
    }
    for (int r = 0; r < repes; r++)
    {
      MPI_Bcast(&mensaje[0], tamano_mensaje, MPI_CHAR, 0, MPI_COMM_WORLD);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    if (rank==0)
    {
      fin = MPI_Wtime();
      printf("Tiempo de la función de MPI: %f\n", (fin-inicio)/repes);
    }
    MPI_Finalize();
}

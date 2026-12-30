// Cuenta los primos hasta 1e7 repartiendo bloques en forma cíclica.
// Mide el tiempo de cálculo y de comunicación de cada proceso según el
// tamaño de bloque, para analizar el balance de carga.

#include <cstdio>
#include <cmath>
#include <mpi.h>
#include <vector>
#include <fstream>
#include <iostream>

using namespace std;

bool es_primo(int n) {
    if (n < 2) return false;
    int limite = static_cast<int>(sqrt(n));
    for (int j = 2; j <= limite; ++j) {
        if (n % j == 0) return false;
    }
    return true;
}

int contar_primos(int inicio, int fin) {
    int conteo = 0;
    for (int i = inicio; i <= fin; ++i) {
        if (es_primo(i)) ++conteo;
    }
    return conteo;
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    vector<int> particiones = {1000, 10000, 100000, 1000000, 2000000};
    int limite_superior = 10000000;
    int total_primos = 0;

    // Resultados para cada partición, esto será guardado por el proceso maestro
    // posición [i * size + j] = partición i, proceso j
    vector<double> tiempos_calculo(size * particiones.size());
    vector<double> tiempos_comunicacion(size * particiones.size());

    // Solo el proceso maestro abre el archivo para escribir
    ofstream archivo;
    if (rank == 0) {
        archivo.open("primos_tiempos.csv");
        if (!archivo.is_open()) {
            std::cerr << "Error al abrir el archivo para escribir." << endl;
            MPI_Finalize();
            return 1;
        }

        // Escribir encabezados en el archivo CSV
        archivo << "Particion,Proceso,Tiempo_Calculo,Tiempo_Comunicacion\n";
    }

    for (int i = 0; i < particiones.size(); i++) {
        int particion = particiones[i];
        // El intervalo [1, 1e7] se divide en bloques de tamaño "particion" y los
        // bloques se reparten en forma cíclica: el bloque b lo calcula el proceso b % size
        int num_bloques = limite_superior / particion;

        double inicio_calculo = MPI_Wtime();
        int conteo_local = 0;
        for (int b = rank; b < num_bloques; b += size) {
            int inicio = b * particion + 1;
            int fin = (b + 1) * particion;
            conteo_local += contar_primos(inicio, fin);
        }
        double fin_calculo = MPI_Wtime();
        double tiempo_calculo = fin_calculo - inicio_calculo;

        double inicio_comunicacion = MPI_Wtime();
        MPI_Reduce(&conteo_local, &total_primos, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
        double fin_comunicacion = MPI_Wtime();
        double tiempo_comunicacion = fin_comunicacion - inicio_comunicacion;

        // El maestro junta los tiempos de todos los procesos para esta partición
        MPI_Gather(&tiempo_calculo, 1, MPI_DOUBLE, &tiempos_calculo[i * size], 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
        MPI_Gather(&tiempo_comunicacion, 1, MPI_DOUBLE, &tiempos_comunicacion[i * size], 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);

        if (rank == 0) {
            printf("Particion %d: %d bloques, total de primos hasta %d = %d\n", particion, num_bloques, limite_superior, total_primos);
        }

        // Sincronizar los procesos antes de pasar a la siguiente partición
        MPI_Barrier(MPI_COMM_WORLD);
    }

    // Solo el proceso maestro escribe en el archivo CSV
    if (rank == 0) {
        for (int i = 0; i < particiones.size(); i++) {
            for (int j = 0; j < size; j++) {
                archivo << particiones[i] << ","  // Partición
                        << j << ","  // Procesador
                        << tiempos_calculo[i * size + j] << ","  // Tiempo de cálculo
                        << tiempos_comunicacion[i * size + j] << "\n";  // Tiempo de comunicación
            }
        }
        archivo.close();
    }

    MPI_Finalize();
    return 0;
}

// Suma de los elementos de una matriz recorriéndola por filas y por columnas.

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

// El tamaño se elige al compilar: g++ -fopenmp -DN=10000 suma_matriz.cpp -o suma_matriz.bin
#ifndef N
#define N 1250  // Tamaño de la matriz
#endif

#define REPES 10  // cantidad de repeticiones de cada medición

// Inicializa la matriz con valores aleatorios
void inicializar_matriz(int matriz[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matriz[i][j] = rand() % 10;  // valores aleatorios entre 0 y 9
        }
    }
}

// Suma secuencial de los elementos de la matriz
int suma_secuencial(int matriz[N][N]) {
    int suma = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            suma += matriz[i][j];
        }
    }
    return suma;
}

// Suma de los elementos de la matriz por filas (paralelo)
int suma_por_filas(int matriz[N][N]) {
    int suma = 0;
    #pragma omp parallel for reduction(+:suma)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            suma += matriz[i][j];
        }
    }
    return suma;
}

// Suma de los elementos de la matriz por columnas (paralelo)
int suma_por_columnas(int matriz[N][N]) {
    int suma = 0;
    #pragma omp parallel for reduction(+:suma)
    for (int j = 0; j < N; j++) {
        for (int i = 0; i < N; i++) {
            suma += matriz[i][j];
        }
    }
    return suma;
}

int main() {
    // La matriz se reserva en forma dinámica: en el stack no entran matrices grandes
    int (*matriz)[N] = (int (*)[N]) malloc(sizeof(int) * N * N);
    inicializar_matriz(matriz);

    int num_threads;
    #pragma omp parallel
    {
        num_threads = omp_get_num_threads();
    }

    int suma_seq, suma_filas, suma_columnas;

    // Mido el tiempo para la suma secuencial (promedio de REPES repeticiones)
    double inicio_secuencial = omp_get_wtime();
    for (int r = 0; r < REPES; r++) {
        suma_seq = suma_secuencial(matriz);
    }
    double fin_secuencial = omp_get_wtime();
    double tiempo_secuencial = (fin_secuencial - inicio_secuencial) / REPES;

    // Mido el tiempo para la suma por filas (paralelo)
    double inicio_filas = omp_get_wtime();
    for (int r = 0; r < REPES; r++) {
        suma_filas = suma_por_filas(matriz);
    }
    double fin_filas = omp_get_wtime();
    double tiempo_filas = (fin_filas - inicio_filas) / REPES;

    // Mido el tiempo para la suma por columnas (paralelo)
    double inicio_columnas = omp_get_wtime();
    for (int r = 0; r < REPES; r++) {
        suma_columnas = suma_por_columnas(matriz);
    }
    double fin_columnas = omp_get_wtime();
    double tiempo_columnas = (fin_columnas - inicio_columnas) / REPES;

    // Muestro los resultados
    printf("Tamaño de la matriz: %dx%d\n", N, N);
    printf("Suma total secuencial: %d, Tiempo: %f segundos\n", suma_seq, tiempo_secuencial);
    printf("Suma total (por filas): %d, Tiempo: %f segundos\n", suma_filas, tiempo_filas);
    printf("Suma total (por columnas): %d, Tiempo: %f segundos\n", suma_columnas, tiempo_columnas);

    // Calculo y muestro speedup y eficiencia
    double speedup_filas = tiempo_secuencial / tiempo_filas;
    double speedup_columnas = tiempo_secuencial / tiempo_columnas;
    double eficiencia_filas = speedup_filas / num_threads;
    double eficiencia_columnas = speedup_columnas / num_threads;

    printf("Número de hilos: %d\n", num_threads);
    printf("Speedup (por filas): %f, Eficiencia: %f\n", speedup_filas, eficiencia_filas);
    printf("Speedup (por columnas): %f, Eficiencia: %f\n", speedup_columnas, eficiencia_columnas);

    free(matriz);
    return 0;
}

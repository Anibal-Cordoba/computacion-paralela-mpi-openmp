#!/bin/bash
# Compila y corre los dos programas de OpenMP en una PC o en un nodo
cd "$(dirname "$0")"
echo "CPU: $(grep -m1 'model name' /proc/cpuinfo | cut -d: -f2)   Hilos disponibles: $(nproc)" > resultados/suma_matriz.txt

# Suma de matriz: varios tamaños de matriz y varias cantidades de hilos
for n in 2000 5000 10000 15000; do
    g++ -fopenmp -DN=$n suma_matriz.cpp -o suma_matriz.bin || exit 1
    for h in 1 2 4 6 8 12; do
        OMP_NUM_THREADS=$h ./suma_matriz.bin >> resultados/suma_matriz.txt
        echo "" >> resultados/suma_matriz.txt
    done
done

# Integración de pi con reduction, critical y ordered
g++ -fopenmp integracion_pi.cpp -o integracion_pi.bin || exit 1
echo "CPU: $(grep -m1 'model name' /proc/cpuinfo | cut -d: -f2)   Hilos disponibles: $(nproc)" > resultados/integracion_pi.txt
./integracion_pi.bin >> resultados/integracion_pi.txt
echo "listo"

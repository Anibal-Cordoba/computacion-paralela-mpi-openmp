#!/bin/bash
# Compila los programas del repositorio.
#   ./compilar.sh          todo
#   ./compilar.sh mpi      solo los de MPI (hace falta mpicxx)
#   ./compilar.sh openmp   solo los de OpenMP
cd "$(dirname "$0")"
que=${1:-todo}

if [ "$que" = mpi ] || [ "$que" = todo ]; then
    for f in 1_red_mpi/*.cpp 2_mpi/*.cpp; do
        echo "mpicxx $f"
        mpicxx "$f" -o "${f%.cpp}.bin" || exit 1
    done
fi

if [ "$que" = openmp ] || [ "$que" = todo ]; then
    for f in 3_openmp/*.cpp; do
        echo "g++ -fopenmp $f"
        g++ -fopenmp "$f" -o "${f%.cpp}.bin" || exit 1
    done
fi

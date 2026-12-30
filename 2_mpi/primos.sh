#!/bin/bash
#SBATCH --job-name=primos                           # nombre para identificar el trabajo
#SBATCH --ntasks=5                                  # 5 procesos
#SBATCH --ntasks-per-node=1                         # un proceso por nodo
#SBATCH --output=primos-%j-salida.txt               # salida del programa (%j = numero de trabajo)
#SBATCH --error=primos-%j-error.txt                 # errores, por separado
#SBATCH --partition=debug                           # particion con todos los nodos

# aqui comienzan los comandos
echo "Nodos asignados: $SLURM_JOB_NODELIST"
srun --mpi=pmi2 ./primos.bin

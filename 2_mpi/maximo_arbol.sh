#!/bin/bash
#SBATCH --job-name=maximo_arbol                     # nombre para identificar el trabajo
#SBATCH --ntasks=5                                  # 5 procesos, uno por nodo
#SBATCH --ntasks-per-node=1
#SBATCH --exclude=nodo15                            # nodo15 estaba ocupado por otros trabajos
#SBATCH --output=maximo_arbol-%j-salida.txt         # salida del programa (%j = numero de trabajo)
#SBATCH --error=maximo_arbol-%j-error.txt           # errores, por separado
#SBATCH --partition=debug                           # particion con todos los nodos

# aqui comienzan los comandos
echo "Nodos asignados: $SLURM_JOB_NODELIST"
srun --mpi=pmi2 ./maximo_arbol.bin

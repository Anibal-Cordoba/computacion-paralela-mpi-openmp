#!/bin/bash
#SBATCH --job-name=matriz_transferencia             # nombre para identificar el trabajo
#SBATCH --ntasks=8                                  # 8 procesos -> matriz de 8x8
#SBATCH --ntasks-per-node=1                         # uno por nodo: cada par se comunica por la red
#SBATCH --output=matriz_transferencia-%j-salida.txt # salida del programa (%j = numero de trabajo)
#SBATCH --error=matriz_transferencia-%j-error.txt   # errores, por separado
#SBATCH --partition=debug                           # particion por defecto (todos los nodos)

# aqui comienzan los comandos
echo "Nodos asignados: $SLURM_JOB_NODELIST"   # para comprobar que los procesos esten en nodos distintos
mpirun ./matriz_transferencia.bin

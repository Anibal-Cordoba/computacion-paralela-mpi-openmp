#!/bin/bash
#SBATCH --job-name=latencia_ancho_banda             # nombre para identificar el trabajo
#SBATCH --ntasks=2                                  # 2 procesos (P0 y P1)
#SBATCH --ntasks-per-node=1                         # uno por nodo: el mensaje pasa por la red
#SBATCH --mem-per-cpu=6000                          # el paquete mas grande es de 4 GiB (por defecto da 5000 MB)
#SBATCH --output=latencia_ancho_banda-%j-salida.txt # salida del programa (%j = numero de trabajo)
#SBATCH --error=latencia_ancho_banda-%j-error.txt   # errores, por separado
#SBATCH --partition=debug                           # particion por defecto (todos los nodos)

# aqui comienzan los comandos
echo "Nodos asignados: $SLURM_JOB_NODELIST"   # para comprobar que los procesos esten en nodos distintos
mpirun ./latencia_ancho_banda.bin

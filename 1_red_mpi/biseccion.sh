#!/bin/bash
#SBATCH --job-name=biseccion                        # nombre para identificar el trabajo
#SBATCH --ntasks=8                                  # mide con 2, 4, 6 y 8 procesos
#SBATCH --ntasks-per-node=1                         # uno por nodo: todo cruza el switch
#SBATCH --output=biseccion-%j-salida.txt            # salida del programa (%j = numero de trabajo)
#SBATCH --error=biseccion-%j-error.txt              # errores, por separado
#SBATCH --partition=debug                           # particion por defecto (todos los nodos)

# aqui comienzan los comandos
echo "Nodos asignados: $SLURM_JOB_NODELIST"   # para comprobar que los procesos esten en nodos distintos
mpirun ./biseccion.bin

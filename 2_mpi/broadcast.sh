#!/bin/bash
#SBATCH --job-name=broadcast                        # nombre para identificar el trabajo
#SBATCH --nodes=5                                   # 5 nodos (nodo15 estaba ocupado por otros trabajos)
#SBATCH --exclude=nodo15
#SBATCH --ntasks-per-node=4                         # hasta 4 procesos por nodo (20 en total)
#SBATCH --output=broadcast-%j-salida.txt            # salida del programa (%j = numero de trabajo)
#SBATCH --error=broadcast-%j-error.txt              # errores, por separado
#SBATCH --partition=debug                           # particion con todos los nodos

# aqui comienzan los comandos
echo "Nodos asignados: $SLURM_JOB_NODELIST"

# de 2 a 5 procesos: uno por nodo, cada envio pasa por la red
for n in 2 3 4 5; do
    srun --mpi=pmi2 -n $n --ntasks-per-node=1 ./broadcast.bin
done

# 10 procesos (2 por nodo) y 20 procesos (4 por nodo)
srun --mpi=pmi2 -n 10 --ntasks-per-node=2 ./broadcast.bin
srun --mpi=pmi2 -n 20 --ntasks-per-node=4 ./broadcast.bin

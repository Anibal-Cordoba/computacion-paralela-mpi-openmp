#!/bin/bash
#SBATCH --job-name=producto_matrices                # nombre para identificar el trabajo
#SBATCH --ntasks=24                                 # hasta 24 procesos (cada nodo tiene 48 nucleos)
#SBATCH --output=producto_matrices-%j-salida.txt    # salida del programa (%j = numero de trabajo)
#SBATCH --error=producto_matrices-%j-error.txt      # errores, por separado
#SBATCH --partition=debug                           # particion con todos los nodos

# aqui comienzan los comandos
echo "Nodos asignados: $SLURM_JOB_NODELIST"
# los tamanos son divisibles por 1, 2, 4, 8, 16 y 24
for tam in 480 960 1440 1920; do
    for n in 1 2 4 8 16 24; do
        srun --mpi=pmi2 -n $n ./producto_matrices.bin $tam
    done
done

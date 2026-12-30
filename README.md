# Computación paralela con MPI y OpenMP

> **English summary.** Parallel computing in C++ with MPI and OpenMP, run through SLURM on a university HPC cluster. The repository covers network benchmarking, a hand-written tree broadcast, parallel dense matrix multiplication, load balancing and OpenMP synchronisation strategies. Main results: a **13.2× speedup on 16 processes (83% efficiency)** for 1920 × 1920 matrices, and a tree broadcast **4.5× faster** than the sequential one with 20 processes, on par with `MPI_Bcast`. Code, SLURM scripts, raw outputs and figures are included.

Trabajos prácticos de Computación de Alto Rendimiento (Facultad de Ingeniería, UNER), 2026.
Autor: Aníbal Córdoba.

**Principales resultados:**

- **Producto de matrices (MPI):** 13,2 veces más rápido con 16 procesos y 14,9 con 24, para matrices de 1920 × 1920.
- **Broadcast en árbol:** 2,4 s para enviar 500 MiB a 20 procesos, frente a 10,8 s en forma secuencial y 2,6 s de `MPI_Bcast`.
- **Red del clúster:** ancho de banda de 1,12 GB/s (9 Gbit/s) entre dos nodos.
- **OpenMP:** en matrices grandes, recorrer por columnas anula la ganancia de paralelizar; por filas se llega a 8,5 veces con 12 hilos.

| Speedup del producto de matrices | Broadcast de 500 MiB |
|---|---|
| ![Speedup](2_mpi/figuras/matrices_speedup.png) | ![Broadcast](2_mpi/figuras/broadcast.png) |

## Estructura

```
├── compilar.sh        compila todos los programas
├── 1_red_mpi/         mediciones de la red del clúster
├── 2_mpi/             comunicación colectiva, producto de matrices y balance de carga
└── 3_openmp/          memoria compartida
```

En las carpetas de MPI, cada programa tiene su `.cpp` y su `.sh` con las directivas de SLURM. Las salidas originales están en `resultados/` y los gráficos en `figuras/`.

## 1. Red del clúster

| Programa | Qué mide | Resultado |
|---|---|---|
| `latencia_ancho_banda` | Tiempo de envío entre dos nodos, de 8 B a 4 GiB | 1,12 GB/s. Los mensajes chicos tardan unos 76 µs, incluida la sincronización con `MPI_Barrier` |
| `matriz_transferencia` | Envío de 500 MiB entre cada par de 5 nodos | Entre 0,45 y 0,60 s según el par: la red no es del todo homogénea |
| `biseccion` | Transferencias simultáneas entre mitades | 1,09, 2,24 y 2,90 GB/s con 2, 4 y 6 procesos. Crece casi linealmente hasta 4, y con 6 queda un 11 % por debajo |

![Regresión de la latencia y el ancho de banda](1_red_mpi/figuras/latencia_regresion.png)

## 2. MPI

### Broadcast propio

`broadcast` implementa la misma operación que `MPI_Bcast` con `MPI_Send` y `MPI_Recv`, de dos maneras. En la secuencial, la raíz envía a todos y el tiempo crece con la cantidad de procesos. En la de árbol, los procesos que ya tienen el dato también lo reenvían, y el tiempo crece en forma logarítmica.

`maximo_arbol` usa la misma idea al revés: encuentra el máximo y el proceso que lo tiene, como `MPI_Reduce` con `MPI_MAXLOC`.

### Producto de matrices

`producto_matrices` reparte las filas de A en partes iguales y envía B completa a cada proceso. El tiempo paralelo incluye el envío y la recolección de los datos.

| Procesos | Tiempo (s) | Speedup | Eficiencia |
|---|---|---|---|
| 1 | 165,6 | 0,99 | 99 % |
| 2 | 84,0 | 1,97 | 98 % |
| 4 | 42,9 | 3,84 | 96 % |
| 8 | 21,8 | 7,55 | 94 % |
| 16 | 12,5 | 13,23 | 83 % |
| 24 | 10,9 | 14,90 | 62 % |

*Matrices de 1920 × 1920, dos productos por medición, todos los procesos en un mismo nodo de 48 núcleos.*

Con matrices de 480 y 960, la eficiencia con 16 procesos baja al 39 % y al 35 %: hay poco cálculo en relación con el costo de comunicar.

El objetivo fue medir la escalabilidad, no el tiempo mínimo. El producto usa el triple bucle clásico, sin bloques ni bibliotecas como BLAS.

### Balance de carga

`primos` cuenta los primos hasta 10⁷ (664.579) con 5 procesos y reparte los números en bloques cíclicos. Verificar un número grande cuesta más que uno chico, así que el tamaño del bloque define el equilibrio:

- Con bloques de 2.000.000, el proceso más cargado trabaja 3,2 veces más que el menos cargado (1,69 s y 0,54 s).
- Con bloques de 1.000, la diferencia baja a 1,1 veces (1,41 s y 1,26 s).

![Tiempo de cálculo por proceso](2_mpi/figuras/primos_calculo.png)

## 3. OpenMP

Corridas en una PC con un AMD Ryzen 5 8600G (12 hilos).

**`suma_matriz`: el orden de acceso importa.** C++ guarda las matrices por filas. Al recorrerlas por columnas se desaprovecha la caché: con una matriz de 15000 × 15000 y 12 hilos, la suma por columnas es más lenta que la secuencial (speedup de 0,77), mientras que por filas llega a 5,6. El mejor caso por filas fue de 8,5, con la matriz de 10000 × 10000.

**`integracion_pi`: cómo sumar los aportes de cada hilo.**

| Esquema | Speedup con 12 hilos | Por qué |
|---|---|---|
| `reduction` | 4,7 | Cada hilo acumula en una copia privada (el mejor valor fue 5,4, con 10 hilos) |
| `critical` | 6,5 | Suma local, y una sola entrada a la sección crítica por hilo |
| `ordered` | 0,42 | Obliga a sumar en orden, así que los hilos se esperan en cada paso |

`reduction` y `critical` hacen casi el mismo trabajo. Se hizo una sola medición por caso, así que su diferencia puede ser variación entre corridas.

![Speedup por esquema](3_openmp/figuras/pi_speedup.png)

## Cómo compilar y correr

Hacen falta `g++` con OpenMP y una implementación de MPI que incluya `mpicxx`.

```bash
bash compilar.sh          # todo
bash compilar.sh openmp   # solo OpenMP
```

En un clúster con SLURM, desde la carpeta del programa:

```bash
cd 2_mpi
sbatch producto_matrices.sh
```

En una PC, sin SLURM:

```bash
mpirun -n 4 2_mpi/producto_matrices.bin 960   # el tamaño debe ser divisible por los procesos
bash 3_openmp/correr.sh                       # reemplaza las salidas de 3_openmp/resultados/
```

La partición (`debug`), el nodo excluido y la opción `--mpi=pmi2` corresponden al clúster donde se corrió, y hay que adaptarlos a otro. `matriz_transferencia.sh` y `biseccion.sh` piden 8 procesos, pero las salidas incluidas son de corridas con 5 y 6 nodos. Los programas de red reservan entre 500 MiB y 4 GiB por proceso.

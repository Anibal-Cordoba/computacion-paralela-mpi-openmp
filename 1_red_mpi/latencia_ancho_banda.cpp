// Tiempo de envío entre dos procesos para mensajes de 8 B a 4 GiB.
// Con esos tiempos se ajusta T = l + n/b (latencia y ancho de banda).

#include <stdio.h>
#include <mpi.h>
#include <cmath>

int main(int argc, char **argv)
{
	int rank, size; //rank: procesador en uso; size: nro total de procesadores;
	MPI_Init(&argc,&argv);
	MPI_Comm_rank(MPI_COMM_WORLD,&rank);
	MPI_Comm_size(MPI_COMM_WORLD,&size);
	MPI_Status status;
	double  starttime, endtime;
	double promedio;
	int peso=30; // si hago que se itere 32 veces termina pasando 4GB de datos
	for (int j=1;j<=peso;j++)
	{
	int tama =  pow(2,j);
	int* paquete = new int[tama];
	MPI_Barrier(MPI_COMM_WORLD);
	starttime=MPI_Wtime();
	for (int i=1;i<9;i++)
	{			
		if(rank==0)
		{
			MPI_Send(paquete,tama,MPI_INT,1,0,MPI_COMM_WORLD);
			
		}
		else if(rank==1)
		{
			MPI_Recv(paquete,tama, MPI_INT,0,0,MPI_COMM_WORLD,&status);
			
		}MPI_Barrier(MPI_COMM_WORLD);	
	}

		
	endtime=MPI_Wtime();
	delete[] paquete;	
	promedio = (endtime-starttime)/8 ;
	
	if (rank==0){
	printf("%d el tiempo promedio en que demoro el proceso fue %lf seg \n",j,promedio);
	}
	}
	MPI_Finalize();
}

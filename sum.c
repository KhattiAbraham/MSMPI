#include<stdio.h>
#include<mpi.h>
#include<stdlib.h>

int main(int argc, char** argv)
{
    int *local_data = NULL;
    int local_sum = 0;
    int chunk_size;

    int *array = NULL;
    int total_sum = 0;
    int size;

    int rank, N = 12;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    chunk_size = N/size;
    local_data = (int*)malloc(chunk_size * sizeof(int));

    if(rank == 0)
    {
        array = (int*)malloc(N * sizeof(int));
        for(int i = 0; i<N; i++)
        {
            array[i] = i+1;
        }
    }

    MPI_Scatter(array, chunk_size, MPI_INT, local_data, chunk_size, MPI_INT, 0, MPI_COMM_WORLD);

    for(int i = 0; i<chunk_size; i++)
    {
        local_sum += local_data[i];
    }

    printf("Process: %d calculated a sum of: %d", rank, local_sum);

    MPI_Reduce(&local_sum, &total_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if(rank == 0)
    {
        printf("Final Sum: %d", total_sum);
        free(array);
    }

    free(local_data);
    MPI_Finalize();

    return 0;
}
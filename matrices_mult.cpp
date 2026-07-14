#include <mpi.h>
#include <fmt/core.h>
#include <vector>

#define MATRIZ_DIM 25

void imprimirMatriz(const std::vector<double> &matriz, int filas, int columnas, int rank)
{
    fmt::print("numero de RANK: {}, filas: {}, columnas: {} \n", rank, filas, columnas);

    for (int i = 0; i < filas; i++)
    {
        for (int j = 0; j < columnas; j++)
        {
            int index = i * columnas + j;
            fmt::print("{} ", matriz[index]);
        }
        fmt::println("");
    }
    fmt::println("----------------------------");
}

void imprimirVector(const std::vector<double> &final, int elementos, int rank)
{
    fmt::print("numero de RANK: {}, numero de elementos: {} \n", rank, elementos);

    for (int i = 0; i < elementos; i++)
    {
        fmt::print("{}", final[i]);
    }
}

void imprimirVectorFinal(const std::vector<double> &vector, int elementos, int rank)
{
    fmt::print("\n========== RESULTADO FINAL UNIDO (RANK {}) ==========\n", rank);
    for (int i = 0; i < elementos; i++)
    {
        if (i % 5 == 0)
            fmt::print("\n[{:2d}]: ", i);
        fmt::print("{:8.1f} ", vector[i]);
    }
    fmt::print("\n====================================================\n");
}

void multiplicarMatiz(
    const std::vector<double> &matriz,
    const std::vector<double> &vector,
    std::vector<double> &resultado,
    int filas, int columas

)
{

    for (int i = 0; i < filas; i++)
    {
        double suma = 0.0;
        for (int j = 0; j < columas; j++)
        {
            int index = i * columas + j;
            suma += matriz[index] * vector[j];
        }
        resultado[i] = suma;
    }
}

int main(int argc, char **argv)
{
    MPI_Init(&argc, &argv);
    int nprocs, rank;
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    std::vector<double> b_local(MATRIZ_DIM);

    int row_per_rank = std::ceil(MATRIZ_DIM * 1.0 / nprocs);
    int filas_total = row_per_rank * nprocs;
    int padding = filas_total - MATRIZ_DIM;

    std::vector<double> A(filas_total * MATRIZ_DIM, 0.0);
    std::vector<double> b(MATRIZ_DIM);
    std::vector<double> x(filas_total);

    if (rank == 0)
    {

        for (int i = 0; i < MATRIZ_DIM; i++)
        {
            for (int j = 0; j < MATRIZ_DIM; j++)
            {
                int index = i * MATRIZ_DIM + j;
                A[index] = i;
            }
        }

        for (int i = 0; i < MATRIZ_DIM; i++)
        {
            b[i] = 1;
        }

        b_local = b;
    }

    MPI_Bcast(
        b_local.data(),
        MATRIZ_DIM,
        MPI_DOUBLE,
        0,
        MPI_COMM_WORLD);
    std::vector<double> local_A(MATRIZ_DIM * row_per_rank);
    std::vector<double> local_x(row_per_rank);

    MPI_Scatter(
        A.data(), MATRIZ_DIM * row_per_rank,
        MPI_DOUBLE, local_A.data(), MATRIZ_DIM * row_per_rank,
        MPI_DOUBLE, 0, MPI_COMM_WORLD);

    multiplicarMatiz(
        local_A, b_local, local_x, row_per_rank, MATRIZ_DIM);

    MPI_Gather(
        local_x.data(), row_per_rank,
        MPI_DOUBLE, x.data(), row_per_rank,
        MPI_DOUBLE, 0, MPI_COMM_WORLD);

    // =================================================================
    // NUEVO: CALCULAR LA SUMA DE TODOS LOS VALORES CON MPI_REDUCE
    // =================================================================

    // 1. Cada proceso calcula la suma de su porción local calculada
    double suma_local = 0.0;
    for (int i = 0; i < row_per_rank; i++)
    {
        suma_local += local_x[i];
    }

    // 2. Variable donde el Rank 0 acumulará el gran total
    double suma_global = 0.0;

    // 3. Reducción colectiva: Todos los ranks ejecutan esta línea juntos
    MPI_Reduce(
        &suma_local,   // Dirección de la variable local con la suma parcial
        &suma_global,  // Dirección de la variable destino (Solo se llenará en el Rank 0)
        1,             // Cantidad de elementos a reducir (1 solo double)
        MPI_DOUBLE,    // Tipo de dato
        MPI_SUM,       // ¡Operación matemática de suma global!
        0,             // Proceso raíz que guardará el resultado
        MPI_COMM_WORLD // Comunicador global
    );
    if (rank == 0)
    {
        imprimirVectorFinal(x, MATRIZ_DIM, rank);
        fmt::print("La suma total de los valores es: {}", suma_global);
    }

    MPI_Finalize();

    return 0;
}

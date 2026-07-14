#include <iostream>
#include <fmt/core.h>
#include <mpi.h>
#include <vector>
#include <cmath>
#include <algorithm>

#define MATRIX_DIM 25

void imprimir_matriz(const std::vector<double> &matriz, int filas, int columnas, int rank)
{
    fmt::print("\n--- Matriz local en RANK_{} (imprimiendo {}x{}) ---\n", rank, filas, columnas);
    for (int i = 0; i < filas; i++)
    {
        for (int j = 0; j < columnas; j++)
        {
            int index = i * columnas + j;
            fmt::print("{:>5.1f} ", matriz[index]);
        }
        fmt::print("\n");
    }
    fmt::print("-------------------------------------------------\n");
}

void imprimir_vector(const std::vector<double> &vector, int elementos, int rank)
{

    for (int i = 0; i < elementos; i++)
    {
        fmt::print("{:>8.1f} ", vector[i]);
    }
    fmt::print("\n-------------------------------------------------\n");
}

void imprimir_resultado_final(const std::vector<double> &vector, int elementos, int rank)
{
    fmt::print("\n========== RESULTADO FINAL UNIDO (RANK {}) ==========\n", rank);
    for (int i = 0; i < elementos; i++)
    {
        if (i % 5 == 0)
            fmt::print("\n[{:2d}]: ", i);

        fmt::print("{:8.1f} ", vector[i]);
    }
    fmt::print("\n=========================================================\n");
}

void multiplicar_matriz_vector(const std::vector<double> &matriz,
                               const std::vector<double> &vector,
                               std::vector<double> &resultado,
                               int filas,
                               int columnas)
{
    for (int i = 0; i < filas; i++)
    {
        double suma = 0.0;

        for (int j = 0; j < columnas; j++)
        {
            int index = i * columnas + j;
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

    int rows_per_rank = std::ceil(MATRIX_DIM * 1.0 / nprocs);
    int total_rows = rows_per_rank * nprocs;
    int padding = total_rows - MATRIX_DIM;

    std::vector<double> A(total_rows * MATRIX_DIM, 0.0);
    std::vector<double> B(MATRIX_DIM);
    std::vector<double> x(total_rows);

    double *ptr_A = nullptr;
    double *ptr_x = nullptr;

    if (rank == 0)
    {

        for (int i = 0; i < MATRIX_DIM; i++)
        {
            for (int j = 0; j < MATRIX_DIM; j++)
            {
                int index = i * MATRIX_DIM + j;
                A[index] = i;
            }
        }

        for (int i = 0; i < MATRIX_DIM; i++)
        {
            B[i] = 1;
        }

        ptr_A = A.data();
        ptr_x = x.data();
    }

    MPI_Bcast(
        B.data(),
        MATRIX_DIM,
        MPI_DOUBLE,
        0,
        MPI_COMM_WORLD);

    std::vector<double> A_local(rows_per_rank * MATRIX_DIM);
    std::vector<double> x_local(rows_per_rank);

    MPI_Scatter(
        ptr_A,
        rows_per_rank * MATRIX_DIM,
        MPI_DOUBLE,
        A_local.data(),
        rows_per_rank * MATRIX_DIM,
        MPI_DOUBLE,
        0,
        MPI_COMM_WORLD);

    multiplicar_matriz_vector(
        A_local,
        B,
        x_local,
        rows_per_rank,
        MATRIX_DIM);

    imprimir_matriz(A_local, rows_per_rank, MATRIX_DIM, rank);
    imprimir_vector(x_local, rows_per_rank, rank);

    MPI_Gather(
        x_local.data(),
        rows_per_rank,
        MPI_DOUBLE,
        ptr_x,
        rows_per_rank,
        MPI_DOUBLE,
        0,
        MPI_COMM_WORLD);

    if (rank == 0)
    {
        imprimir_resultado_final(x, MATRIX_DIM, rank);

        fmt::print("\nVector completo con padding:\n");
        imprimir_vector(x, total_rows, rank);
    }

    MPI_Finalize();
    return 0;
}
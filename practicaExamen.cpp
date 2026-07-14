#include <mpi.h>
#include <fmt/core.h>
#include <vector>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

void escala_grises(
    const std::vector<uint8_t> &rgba_original,
    std::vector<uint8_t> &gris,
    int filas, int columnas)
{
    for (int i = 0; i < filas; i++)
    {
        for (int j = 0; j < columnas; j++)
        {
            int index = (i * columnas + j) * 4;

            uint8_t r = rgba_original[index];
            uint8_t g = rgba_original[index + 1];
            uint8_t b = rgba_original[index + 2];

            double valor_gris = 0.21 * r + 0.72 * g + 0.07 * b;
            uint8_t gris_t = (uint8_t)valor_gris;

            gris[index] = gris_t;
            gris[index + 1] = gris_t;
            gris[index + 2] = gris_t;
        }
    }
}

int main(int argc, char **argv)
{
    MPI_Init(&argc, &argv);

    int nprocs, rank;
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    int alto = 0, ancho = 0, canales = 0;

    uint8_t *pixeles_rgba_disco = nullptr;
    if (rank == 0)
    {
        pixeles_rgba_disco = stbi_load("original.jpg", &ancho, &alto, &canales, STBI_rgb_alpha);
        canales = 4; // Exigido por el examen
    }

    MPI_Bcast(&alto, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&ancho, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int rows_per_rank = std::ceil(alto * 1.0 / nprocs);
    int total_rows = rows_per_rank * nprocs;
    int padding = total_rows - alto;

    std::vector<uint8_t> original(total_rows * ancho * 4);
    std::vector<uint8_t> gris(total_rows * ancho * 4);

    if (rank == 0)
    {
        int total_pixel_rgba = alto * ancho * 4;

        for (int i = 0; i < total_pixel_rgba; i++)
        {
            original[i] = pixeles_rgba_disco[i];
        }
    }
    std::vector<uint8_t> original_local(total_rows * ancho * 4);
    std::vector<uint8_t> gris_local(total_rows * ancho * 4);

    MPI_Scatter(
        original.data(), alto * ancho * 4,
        MPI_UINT8_T,
        original_local.data(), alto * ancho * 4,
        MPI_UINT8_T,
        0, MPI_COMM_WORLD);

    escala_grises(original_local, gris_local, rows_per_rank, ancho);

    MPI_Gather(
        gris_local.data(), alto * ancho * 4,
        MPI_UINT8_T,
        gris.data(), alto * ancho * 4,
        MPI_UINT8_T,
        0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        std::vector<uint8_t> gris_final_sin_padding(alto * ancho * 1);
        for (int i = 0; i < alto * ancho; i++)
        {

            gris_final_sin_padding[i] = gris[i * 4];
        }
        stbi_write_png("img-gris.png", ancho, alto, STBI_grey, gris_final_sin_padding.data(), ancho);
    }

    MPI_Finalize();
    return 0;
}
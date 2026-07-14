cmake_minimum_required(VERSION 3.16)

project(ejemplo_mpi)
 

find_package(fmt CONFIG REQUIRED)

set(MPI_ROOT "C:/oneAPI/mpi/latest")
set(MPI_INCLUDE "${MPI_ROOT}/include")
set(MPI_LIB "${MPI_ROOT}/lib")

include_directories(
    ${MPI_INCLUDE}
)

add_executable(matrices-mult 
    matrices_mult.cpp )

target_link_libraries(matrices-mult PRIVATE 
    fmt::fmt 
    ${MPI_LIB}/impi.lib)

    # add_executable(matrices-mult-8 
    #     matrices_multi_n8.cpp )

    #     target_link_libraries(matrices-mult-8 PRIVATE 
    #         fmt::fmt 
    #         ${MPI_LIB}/impi.lib)

    add_executable(procesamientoImagen procesamientoImagen.cpp)
target_include_directories(procesamientoImagen PRIVATE ${MPI_INCLUDE})
target_link_libraries(procesamientoImagen PRIVATE fmt::fmt ${MPI_LIB}/impi.lib)

    add_executable(practicaExamen practicaExamen.cpp)
target_include_directories(practicaExamen PRIVATE ${MPI_INCLUDE})
target_link_libraries(practicaExamen PRIVATE fmt::fmt ${MPI_LIB}/impi.lib)

add_executable(procesamientoImagen_n8 procesamientoImagen_n8.cpp)
target_include_directories(procesamientoImagen_n8 PRIVATE ${MPI_INCLUDE})
target_link_libraries(procesamientoImagen_n8 PRIVATE fmt::fmt ${MPI_LIB}/impi.lib)

add_executable(matrices_comunicacion_colectiva matrices_comunicacion_colectiva.cpp)
target_include_directories(matrices_comunicacion_colectiva PRIVATE ${MPI_INCLUDE})
target_link_libraries(matrices_comunicacion_colectiva PRIVATE fmt::fmt ${MPI_LIB}/impi.lib)

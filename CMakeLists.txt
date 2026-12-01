cmake_minimum_required(VERSION 3.25)

project(
    stereon
    VERSION 0.1.0
    LANGUAGES CXX
)

include(CTest)

find_package(tinyobjloader CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(OpenMP REQUIRED)

# =========================================================================== #

add_library(
    stereon
    STATIC
        src/geometry/mesh.cpp
        src/geometry/triangle.cpp
        src/geometry/mesh_validation.cpp
        src/geometry/mesh_analysis.cpp
        src/geometry/mesh_topology.cpp
        src/geometry/mesh_smoothing.cpp
        src/geometry/mesh_quality.cpp
        src/geometry/cotangent_smoothing.cpp
        src/geometry/cotangent_weights.cpp

        src/io/obj_loader.cpp
        src/io/obj_exporter.cpp

        src/math/aabb.cpp

        src/cli/arguments.cpp

        src/benchmark/mesh_benchmark.cpp
)

target_link_libraries(
    stereon
    PRIVATE
        tinyobjloader::tinyobjloader
    PUBLIC
        glm::glm
        OpenMP::OpenMP_CXX
)

target_include_directories(
    stereon
    PUBLIC
        "include"
)

# =========================================================================== #

add_executable(
    stereon_cli
        src/main.cpp
)

target_link_libraries(
    stereon_cli
    PRIVATE
        stereon
)

# =========================================================================== #

find_package(Catch2 CONFIG REQUIRED)

add_executable(
    stereon_tests
        tests/mesh.test.cpp
        tests/mesh_analysis.test.cpp
        tests/mesh_topology.test.cpp
        tests/mesh_smoothing.test.cpp
        tests/mesh_io.test.cpp
        tests/mesh_quality.test.cpp
        tests/cotangent_smoothing.test.cpp
        tests/cotangent_weights.test.cpp
)

target_link_libraries(
    stereon_tests
    PRIVATE
        stereon
        Catch2::Catch2WithMain
)

include(Catch)
catch_discover_tests(stereon_tests)

# =========================================================================== #
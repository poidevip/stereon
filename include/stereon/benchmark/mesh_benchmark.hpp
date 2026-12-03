
#ifndef MESH_BENCHMARK_HPP
#define MESH_BENCHMARK_HPP

#include "stereon/geometry/mesh.hpp"
#include <stereon/geometry/mesh_smoothing.hpp>

#include <string>
#include <vector>

namespace stereon {

/**
 * @brief Stores the performance results of a mesh smoothing benchmark.
 *
 * Contains information about the smoothing algorithm, the input mesh,
 * and the execution performance measured during benchmarking.
 */
struct BenchmarkResult {
    /// @brief Name of the smoothing algorithm being benchmarked.
    std::string algorithm;

    /// @brief Number of smoothing iterations performed.
    int iterations = 0;

    /// @brief Number of vertices in the input mesh.
    int vertexCount = 0;

    /// @brief Number of triangles in the input mesh.
    int triangleCount = 0;

    /// @brief Total median execution time in milliseconds.
    double totalTimeMs = 0.0;

    /// @brief Average execution time per smoothing iteration in milliseconds.
    double averageIterationTimeMs = 0.0;

    /// @brief Number of vertex passes processed per second.
    double verticesPerSecond = 0.0;
};

/**
 * @brief Benchmarks the available mesh smoothing algorithms.
 *
 * Executes the smoothing algorithms on the provided mesh using
 * the specified settings and collects their performance metrics.
 *
 * The results include execution time, average iteration time,
 * and vertex processing throughput for each algorithm.
 *
 * @param mesh Input mesh used for benchmarking.
 * @param settings Configuration parameters shared by the smoothing algorithms.
 *
 * @return Vector of BenchmarkResult structures containing the
 *         performance measurements for each smoothing algorithm.
 */
std::vector<BenchmarkResult> benchmarkSmoothing(
    const Mesh& mesh,
    const SmoothingSettings& settings
);

}

#endif // MESH_BENCHMARK_HPP

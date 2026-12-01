#ifndef MESH_BENCHMARK_HPP
#define MESH_BENCHMARK_HPP

#include "stereon/geometry/mesh.hpp"
#include <stereon/geometry/mesh_smoothing.hpp>

#include <string>
#include <vector>

namespace stereon {

struct BenchmarkResult {
    std::string algorithm;

    int iterations = 0;
    int vertexCount = 0;
    int triangleCount = 0;

    double totalTimeMs = 0.0;
    double averageIterationTimeMs = 0.0;
    double verticesPerSecond = 0.0;
};

std::vector<BenchmarkResult> benchmarkSmoothing(
    const Mesh& mesh,
    const SmoothingSettings& settings
);

}

#endif // MESH_BENCHMARK_HPP
#include <stereon/benchmark/mesh_benchmark.hpp>

#include <stereon/geometry/cotangent_smoothing.hpp>
#include <stereon/geometry/mesh_topology.hpp>

#include <algorithm>
#include <chrono>
#include <functional>
#include <vector>

namespace stereon {

using Clock = std::chrono::steady_clock;

using SmoothingFunction = std::function<void(
    Mesh&,
    const MeshTopology&,
    const SmoothingSettings&
)>;

static double measureOnce(
    const Mesh& originalMesh,
    const MeshTopology& topology,
    const SmoothingSettings& settings,
    const SmoothingFunction& algorithm
) {
    Mesh mesh = originalMesh;

    const auto start = Clock::now();

    algorithm(mesh, topology, settings);

    const auto end = Clock::now();

    return std::chrono::duration<double, std::milli>(
        end - start
    ).count();
}

static double median(std::vector<double> values) {
    std::sort(values.begin(), values.end());

    const size_t middle = values.size() / 2;

    if (values.size() % 2 == 0) {
        return (values[middle - 1] + values[middle]) * 0.5;
    }

    return values[middle];
}

static BenchmarkResult measure(
    const std::string& name,
    const Mesh& mesh,
    const MeshTopology& topology,
    const SmoothingSettings& settings,
    const SmoothingFunction& algorithm,
    int runs,
    int passesPerIteration
) {
    // Warm-up.
    measureOnce(mesh, topology, settings, algorithm);

    std::vector<double> measurements;
    measurements.reserve(runs);

    for (int i = 0; i < runs; ++i) {
        measurements.push_back(
            measureOnce(mesh, topology, settings, algorithm)
        );
    }

    const double elapsed = median(measurements);

    BenchmarkResult result;

    result.algorithm = name;
    result.iterations = settings.iterations;
    result.vertexCount = mesh.getVertexCount();
    result.triangleCount = mesh.getTriangleCount();

    result.totalTimeMs = elapsed;

    result.averageIterationTimeMs =
        settings.iterations > 0
            ? elapsed / settings.iterations
            : 0.0;

    const double vertexPasses =
        static_cast<double>(result.vertexCount) *
        settings.iterations *
        passesPerIteration;

    result.verticesPerSecond =
        elapsed > 0.0
            ? vertexPasses / (elapsed / 1000.0)
            : 0.0;

    return result;
}

std::vector<BenchmarkResult> benchmarkSmoothing(
    const Mesh& mesh,
    const SmoothingSettings& settings
) {
    constexpr int runs = 5;

    const MeshTopology topology(mesh);

    std::vector<BenchmarkResult> results;

    results.push_back(measure(
        "Laplacian",
        mesh,
        topology,
        settings,
        laplacianSmooth,
        runs,
        1
    ));

    results.push_back(measure(
        "Taubin",
        mesh,
        topology,
        settings,
        taubinSmooth,
        runs,
        2
    ));

    results.push_back(measure(
        "Cotangent",
        mesh,
        topology,
        settings,
        cotangentSmooth,
        runs,
        2
    ));

    return results;
}

}
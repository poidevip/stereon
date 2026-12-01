#include <stereon/geometry/cotangent_smoothing.hpp>
#include <stereon/geometry/cotangent_weights.hpp>

#include <cmath>
#include <stdexcept>
#include <vector>

namespace stereon {

static void smoothPass(
    Mesh& mesh,
    const MeshTopology& topology,
    const CotangentWeights& cotangentWeights,
    float factor,
    bool preserveBoundary
) {
    const auto& vertices = mesh.getVertices();

    if (cotangentWeights.getVertexCount() !=
        static_cast<int>(vertices.size()) ||
        topology.getVertexNeighbors().size() != vertices.size()) {
        throw std::invalid_argument(
            "Mesh topology or cotangent weights do not match mesh"
        );
    }

    std::vector<glm::vec3> newPositions = vertices;

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < static_cast<int>(vertices.size()); ++i) {
        if (preserveBoundary && topology.isBoundaryVertex(i)) {
            continue;
        }

        glm::vec3 displacement(0.0f);
        float weightSum = 0.0f;

        const int start = cotangentWeights.getNeighborStart(i);
        const int end = cotangentWeights.getNeighborEnd(i);

        for (int j = start; j < end; ++j) {
            const int neighbor = cotangentWeights.getNeighbor(j);
            const float weight = cotangentWeights.getWeight(j);

            displacement +=
                weight * (vertices[neighbor] - vertices[i]);

            weightSum += weight;
        }

        if (std::abs(weightSum) > 1e-12f) {
            newPositions[i] +=
                factor * displacement / weightSum;
        }
    }

    for (int i = 0; i < static_cast<int>(newPositions.size()); ++i) {
        mesh.setVertex(i, newPositions[i]);
    }
}

void cotangentSmooth(
    Mesh& mesh,
    const MeshTopology& topology,
    const SmoothingSettings& settings
) {
    if (settings.iterations < 0 ||
        !std::isfinite(settings.lambda) ||
        !std::isfinite(settings.mu)) {
        throw std::invalid_argument("Invalid smoothing settings");
    }

    // Build weighted adjacency only once.
    const CotangentWeights weights(mesh);

    for (int i = 0; i < settings.iterations; ++i) {
        smoothPass(
            mesh,
            topology,
            weights,
            settings.lambda,
            settings.preserveBoundary
        );

        smoothPass(
            mesh,
            topology,
            weights,
            settings.mu,
            settings.preserveBoundary
        );
    }
}

}
#include <stereon/geometry/mesh_smoothing.hpp>

#include <glm/vec3.hpp>

#include <cmath>
#include <stdexcept>
#include <vector>

namespace stereon {

static void smoothPass(
    Mesh& mesh,
    const MeshTopology& topology,
    float factor,
    bool preserveBoundary
) {
    const auto& neighbors = topology.getVertexNeighbors();
    const auto& vertices = mesh.getVertices();

    if (neighbors.size() != vertices.size()) {
        throw std::invalid_argument(
            "Mesh topology does not match mesh vertex count"
        );
    }

    std::vector<glm::vec3> newPositions = vertices;

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < static_cast<int>(vertices.size()); ++i) {
        if (preserveBoundary && topology.isBoundaryVertex(i)) {
            continue;
        }

        const auto& adjacent = neighbors[i];

        if (adjacent.empty()) {
            continue;
        }

        glm::vec3 average(0.0f);

        for (const int neighbor : adjacent) {
            average += vertices[neighbor];
        }

        average /= static_cast<float>(adjacent.size());

        newPositions[i] = vertices[i] +
            factor * (average - vertices[i]);
    }

    // Apply all updates after computation is complete.
    for (int i = 0; i < static_cast<int>(newPositions.size()); ++i) {
        mesh.setVertex(i, newPositions[i]);
    }
}

static void validateSettings(const SmoothingSettings& settings) {
    if (settings.iterations < 0) {
        throw std::invalid_argument(
            "Smoothing iterations cannot be negative"
        );
    }

    if (!std::isfinite(settings.lambda) ||
        !std::isfinite(settings.mu)) {
        throw std::invalid_argument(
            "Smoothing factors must be finite"
        );
    }
}

void laplacianSmooth(
    Mesh& mesh,
    const MeshTopology& topology,
    const SmoothingSettings& settings
) {
    validateSettings(settings);

    for (int i = 0; i < settings.iterations; ++i) {
        smoothPass(
            mesh,
            topology,
            settings.lambda,
            settings.preserveBoundary
        );
    }
}

void taubinSmooth(
    Mesh& mesh,
    const MeshTopology& topology,
    const SmoothingSettings& settings
) {
    validateSettings(settings);

    for (int i = 0; i < settings.iterations; ++i) {
        smoothPass(
            mesh,
            topology,
            settings.lambda,
            settings.preserveBoundary
        );

        smoothPass(
            mesh,
            topology,
            settings.mu,
            settings.preserveBoundary
        );
    }
}

}
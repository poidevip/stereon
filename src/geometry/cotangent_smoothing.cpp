#include <stereon/geometry/cotangent_smoothing.hpp>

#include <glm/geometric.hpp>

#include <cmath>
#include <stdexcept>
#include <unordered_map>
#include <vector>

namespace stereon {

using WeightMap = std::unordered_map<int, float>;

static float computeCotangent(
    const glm::vec3& a,
    const glm::vec3& b
) {
    const float denominator = glm::length(glm::cross(a, b));

    if (denominator <= 1e-12f) {
        return 0.0f;
    }

    return glm::dot(a, b) / denominator;
}

static std::vector<WeightMap> computeWeights(const Mesh& mesh) {
    const auto& vertices = mesh.getVertices();
    const auto& triangles = mesh.getTriangles();

    std::vector<WeightMap> weights(vertices.size());

    for (const auto& triangle : triangles) {
        const int a = triangle.v0;
        const int b = triangle.v1;
        const int c = triangle.v2;

        const auto& pa = vertices[a];
        const auto& pb = vertices[b];
        const auto& pc = vertices[c];

        const float cotA = computeCotangent(pb - pa, pc - pa);
        const float cotB = computeCotangent(pa - pb, pc - pb);
        const float cotC = computeCotangent(pa - pc, pb - pc);

        weights[b][c] += cotA;
        weights[c][b] += cotA;

        weights[a][c] += cotB;
        weights[c][a] += cotB;

        weights[a][b] += cotC;
        weights[b][a] += cotC;
    }

    return weights;
}

static void smoothPass(
    Mesh& mesh,
    const MeshTopology& topology,
    float factor,
    bool preserveBoundary
) {
    const auto& vertices = mesh.getVertices();

    if (topology.getVertexNeighbors().size() != vertices.size()) {
        throw std::invalid_argument(
            "Mesh topology does not match mesh vertex count"
        );
    }

    const auto weights = computeWeights(mesh);

    std::vector<glm::vec3> newPositions = vertices;

    for (int i = 0; i < static_cast<int>(vertices.size()); ++i) {
        if (preserveBoundary && topology.isBoundaryVertex(i)) {
            continue;
        }

        glm::vec3 displacement(0.0f);
        float weightSum = 0.0f;

        for (const auto& [neighbor, weight] : weights[i]) {
            displacement += weight * (vertices[neighbor] - vertices[i]);
            weightSum += weight;
        }

        if (std::abs(weightSum) > 1e-12f) {
            newPositions[i] += factor * displacement / weightSum;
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

    for (int i = 0; i < settings.iterations; ++i) {
        smoothPass(
            mesh, topology, settings.lambda,
            settings.preserveBoundary
        );

        smoothPass(
            mesh, topology, settings.mu,
            settings.preserveBoundary
        );
    }
}

}
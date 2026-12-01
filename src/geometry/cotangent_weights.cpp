#include <stereon/geometry/cotangent_weights.hpp>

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

CotangentWeights::CotangentWeights(const Mesh& mesh) {
    const auto& vertices = mesh.getVertices();
    const auto& triangles = mesh.getTriangles();

    const int vertexCount = static_cast<int>(vertices.size());

    // Temporary adjacency used only during construction.
    std::vector<WeightMap> adjacency(vertexCount);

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

        adjacency[b][c] += cotA;
        adjacency[c][b] += cotA;

        adjacency[a][c] += cotB;
        adjacency[c][a] += cotB;

        adjacency[a][b] += cotC;
        adjacency[b][a] += cotC;
    }

    // Compute CSR offsets.
    offsets.resize(vertexCount + 1, 0);

    for (int i = 0; i < vertexCount; ++i) {
        offsets[i + 1] =
            offsets[i] + static_cast<int>(adjacency[i].size());
    }

    neighbors.resize(offsets.back());
    weights.resize(offsets.back());

    // Flatten adjacency into contiguous arrays.
    for (int i = 0; i < vertexCount; ++i) {
        int index = offsets[i];

        for (const auto& [neighbor, weight] : adjacency[i]) {
            neighbors[index] = neighbor;
            weights[index] = weight;
            ++index;
        }
    }
}

int CotangentWeights::getNeighborStart(int vertex) const {
    return offsets[vertex];
}

int CotangentWeights::getNeighborEnd(int vertex) const {
    return offsets[vertex + 1];
}

int CotangentWeights::getNeighbor(int index) const {
    return neighbors[index];
}

float CotangentWeights::getWeight(int index) const {
    return weights[index];
}

int CotangentWeights::getVertexCount() const {
    return static_cast<int>(offsets.size()) - 1;
}

}
#include "stereon/geometry/mesh_validation.hpp"

#include <glm/geometric.hpp>

#include <cmath>

namespace stereon {

bool MeshValidationReport::isValid() const noexcept {
    return 
        nonFiniteVertices == 0 
        && degenerateTriangles == 0 
        && repeatedIndexTriangles == 0;
}

MeshValidationReport validateMesh(const Mesh& mesh) {
    MeshValidationReport report;

    const auto& vertices = mesh.getVertices();
    const auto& triangles = mesh.getTriangles();

    for (const auto& vertex : vertices) {
        if (
            !std::isfinite(vertex.x)
            || !std::isfinite(vertex.y) 
            || !std::isfinite(vertex.z)
        ) {
            ++report.nonFiniteVertices;
        }
    }

    constexpr double epsilon = 1e-12f;

    for (const auto& triangle : triangles) {
        if (
            triangle.v0 == triangle.v1
            || triangle.v1 == triangle.v2
            || triangle.v2 == triangle.v0
        ) {
            ++report.repeatedIndexTriangles;
            continue;
        }

        const auto& a = vertices[triangle.v0];
        const auto& b = vertices[triangle.v1];
        const auto& c = vertices[triangle.v2];

        const glm::vec3 cross = glm::cross(b - a, c - a);

        if (glm::dot(cross, cross) <= epsilon) {
            ++report.degenerateTriangles;
        }
    }

    return report;
}

}
#include <stereon/geometry/mesh_analysis.hpp>

#include <glm/geometric.hpp>

#include <cmath>

namespace stereon {

MeshAnalysisResult analyzeMesh(const Mesh& mesh) {
    MeshAnalysisResult result {};

    const auto& vertices = mesh.getVertices();
    const auto& triangles = mesh.getTriangles();

    result.faceNormals.reserve(triangles.size());
    result.vertexNormals.resize(vertices.size(), glm::vec3(0.0f));

    // Compute bounds.
    for (const auto& vertex : vertices) {
        result.bounds.expand(vertex);
    }

    // Compute geometric measurements and normals.
    for (const auto& triangle : triangles) {
        const glm::vec3& a = vertices[triangle.v0];
        const glm::vec3& b = vertices[triangle.v1];
        const glm::vec3& c = vertices[triangle.v2];

        const glm::vec3 normal = glm::cross(b - a, c - a);

        const float doubleArea = glm::length(normal);

        result.surfaceArea += static_cast<double>(doubleArea) * 0.5;

        // Signed volume contribution.
        result.signedVolume +=
            static_cast<double>(glm::dot(a, glm::cross(b, c))) / 6.0;

        // Face normal.
        const glm::vec3 faceNormal =
            doubleArea > 1e-12f
                ? normal / doubleArea
                : glm::vec3(0.0f);

        result.faceNormals.push_back(faceNormal);

        // Area-weighted vertex normal accumulation.
        result.vertexNormals[triangle.v0] += normal;
        result.vertexNormals[triangle.v1] += normal;
        result.vertexNormals[triangle.v2] += normal;
    }

    // Normalize accumulated vertex normals.
    for (auto& normal : result.vertexNormals) {
        const float length = glm::length(normal);

        if (length > 1e-12f) {
            normal /= length;
        }
    }

    return result;
}

}
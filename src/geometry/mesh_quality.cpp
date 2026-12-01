#include <stereon/geometry/mesh_quality.hpp>

#include <glm/geometric.hpp>

#include <algorithm>
#include <cmath>

namespace stereon {

bool MeshQualityReport::isValid() const noexcept {
    return degenerateTriangles == 0;
}

static float computeAngle(
    const glm::vec3& a,
    const glm::vec3& b
) {
    const float denominator = glm::length(a) * glm::length(b);

    if (denominator <= 1e-12f) {
        return 0.0f;
    }

    const float cosine = glm::clamp(
        glm::dot(a, b) / denominator,
        -1.0f,
        1.0f
    );

    constexpr float radiansToDegrees = 57.2957795131f;

    return std::acos(cosine) * radiansToDegrees;
}

MeshQualityReport analyzeMeshQuality(const Mesh& mesh) {
    MeshQualityReport report;

    const auto& vertices = mesh.getVertices();
    const auto& triangles = mesh.getTriangles();

    double aspectRatioSum = 0.0;

    for (const auto& triangle : triangles) {
        const auto& a = vertices[triangle.v0];
        const auto& b = vertices[triangle.v1];
        const auto& c = vertices[triangle.v2];

        const float ab = glm::length(b - a);
        const float bc = glm::length(c - b);
        const float ca = glm::length(a - c);

        const float longestEdge = std::max({ab, bc, ca});

        const float area =
            0.5f * glm::length(glm::cross(b - a, c - a));

        if (area <= 1e-12f || ab <= 1e-12f ||
            bc <= 1e-12f || ca <= 1e-12f) {
            ++report.degenerateTriangles;
            continue;
        }

        const float angleA = computeAngle(b - a, c - a);
        const float angleB = computeAngle(a - b, c - b);
        const float angleC = computeAngle(a - c, b - c);

        report.minAngle = std::min(
            report.minAngle,
            std::min({angleA, angleB, angleC})
        );

        report.maxAngle = std::max(
            report.maxAngle,
            std::max({angleA, angleB, angleC})
        );

        const float semiPerimeter = (ab + bc + ca) * 0.5f;
        const float inradius = area / semiPerimeter;

        const float aspectRatio =
            longestEdge / (2.0f * 1.73205080757f * inradius);

        aspectRatioSum += aspectRatio;

        report.maxAspectRatio = std::max(
            report.maxAspectRatio,
            aspectRatio
        );

        ++report.triangleCount;
    }

    if (report.triangleCount > 0) {
        report.averageAspectRatio =
            aspectRatioSum / report.triangleCount;
    }
    else {
        report.minAngle = 0.0f;
    }

    return report;
}

}
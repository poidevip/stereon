#ifndef MESH_QUALITY_HPP
#define MESH_QUALITY_HPP

#include <stereon/geometry/mesh.hpp>

namespace stereon {

struct MeshQualityReport {
    int degenerateTriangles = 0;

    float minAngle = 180.0f;
    float maxAngle = 0.0f;

    double averageAspectRatio = 0.0;
    float maxAspectRatio = 0.0;

    int triangleCount = 0;

    bool isValid() const noexcept;
};

MeshQualityReport analyzeMeshQuality(const Mesh& mesh);

}

#endif // MESH_QUALITY_HPP
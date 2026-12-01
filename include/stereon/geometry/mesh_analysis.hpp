#ifndef MESH_ANALYSIS_HPP
#define MESH_ANALYSIS_HPP

#include "stereon/geometry/Mesh.hpp"
#include "stereon/math/AABB.hpp"

#include <glm/vec3.hpp>

#include <vector>

namespace stereon {

struct MeshAnalysisResult {
    AABB bounds {};

    double surfaceArea = 0.0;
    double signedVolume = 0.0;

    std::vector<glm::vec3> faceNormals {};
    std::vector<glm::vec3> vertexNormals {};
};

MeshAnalysisResult analyzeMesh(const Mesh& mesh);

}

#endif // MESH_ANALYSIS_HPP
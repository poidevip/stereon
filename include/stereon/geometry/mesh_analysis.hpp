
#ifndef MESH_ANALYSIS_HPP
#define MESH_ANALYSIS_HPP

#include "stereon/geometry/Mesh.hpp"
#include "stereon/math/AABB.hpp"

#include <glm/vec3.hpp>

#include <vector>

namespace stereon {

/**
 * @brief Stores the geometric analysis results of a mesh.
 *
 * Contains geometric properties and normal vectors computed
 * from a mesh, including its bounding box, surface area,
 * signed volume, face normals, and vertex normals.
 */
struct MeshAnalysisResult {
    /// @brief Axis-aligned bounding box enclosing the mesh.
    AABB bounds {};

    /// @brief Total surface area of the mesh.
    double surfaceArea = 0.0;

    /// @brief Signed volume enclosed by the mesh.
    ///
    /// The sign depends on the orientation of the mesh faces.
    double signedVolume = 0.0;

    /// @brief Normal vectors computed for each face of the mesh.
    std::vector<glm::vec3> faceNormals {};

    /// @brief Normal vectors computed for each vertex of the mesh.
    std::vector<glm::vec3> vertexNormals {};
};

/**
 * @brief Analyzes the geometric properties of a mesh.
 *
 * Computes the bounding box, surface area, signed volume,
 * face normals, and vertex normals of the provided mesh.
 *
 * The computed properties are returned together in a
 * MeshAnalysisResult structure.
 *
 * @param mesh Input mesh to analyze.
 *
 * @return MeshAnalysisResult containing the computed geometric
 *         properties and normal vectors.
 *
 * @note The input mesh is not modified.
 */
MeshAnalysisResult analyzeMesh(const Mesh& mesh);

}

#endif // MESH_ANALYSIS_HPP

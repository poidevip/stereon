
#ifndef MESH_VALIDATION_HPP
#define MESH_VALIDATION_HPP

#include "stereon/geometry/Mesh.hpp"

namespace stereon {

/**
 * @brief Stores the results of a mesh validation operation.
 *
 * Contains counters describing potential structural and geometric
 * issues detected in a mesh, including non-finite vertex coordinates,
 * degenerate triangles, and triangles with repeated vertex indices.
 *
 * Provides a method to determine whether the mesh passes
 * the validation criteria.
 */
struct MeshValidationReport {
    /// @brief Number of vertices containing non-finite coordinates.
    int nonFiniteVertices = 0;

    /// @brief Number of degenerate triangles detected in the mesh.
    int degenerateTriangles = 0;

    /// @brief Number of triangles containing repeated vertex indices.
    int repeatedIndexTriangles = 0;

    /**
     * @brief Checks whether the mesh passes the validation criteria.
     *
     * Evaluates the validation results to determine whether
     * any of the reported mesh issues were detected.
     *
     * @return True if the mesh is valid, false otherwise.
     */
    bool isValid() const noexcept;
};

/**
 * @brief Validates the structure and geometric data of a mesh.
 *
 * Checks the mesh for invalid vertex coordinates, degenerate
 * triangles, and triangles containing repeated vertex indices.
 *
 * The validation results are returned in a MeshValidationReport
 * structure.
 *
 * @param mesh Input mesh to validate.
 *
 * @return MeshValidationReport containing the detected validation issues.
 *
 * @note The input mesh is not modified.
 */
MeshValidationReport validateMesh(const Mesh& mesh);

}

#endif // MESH_VALIDATION_HPP

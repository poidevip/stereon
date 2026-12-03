
#ifndef MESH_QUALITY_HPP
#define MESH_QUALITY_HPP

#include <stereon/geometry/mesh.hpp>

namespace stereon {

/**
 * @brief Stores the quality metrics of a triangular mesh.
 *
 * Contains information about degenerate triangles, triangle angles,
 * aspect ratios, and the total number of triangles.
 *
 * These metrics can be used to evaluate the geometric quality
 * and validity of a mesh.
 */
struct MeshQualityReport {
    /// @brief Number of degenerate triangles detected in the mesh.
    int degenerateTriangles = 0;

    /// @brief Smallest interior angle found among all triangles, in degrees.
    float minAngle = 180.0f;

    /// @brief Largest interior angle found among all triangles, in degrees.
    float maxAngle = 0.0f;

    /// @brief Average aspect ratio across all triangles.
    double averageAspectRatio = 0.0;

    /// @brief Maximum aspect ratio found among all triangles.
    float maxAspectRatio = 0.0f;

    /// @brief Total number of triangles in the mesh.
    int triangleCount = 0;

    /**
     * @brief Checks whether the mesh satisfies the quality validity criteria.
     *
     * Evaluates the report to determine whether the analyzed mesh
     * is considered valid according to its quality metrics.
     *
     * @return True if the mesh passes the validity criteria,
     *         false otherwise.
     */
    bool isValid() const noexcept;
};

/**
 * @brief Analyzes the geometric quality of a triangular mesh.
 *
 * Evaluates the mesh by examining degenerate triangles, interior
 * angles, and triangle aspect ratios.
 *
 * The computed metrics are stored in a MeshQualityReport structure,
 * which can subsequently be used to assess mesh validity.
 *
 * @param mesh Input mesh to analyze.
 *
 * @return MeshQualityReport containing the computed quality metrics.
 *
 * @note The input mesh is not modified.
 */
MeshQualityReport analyzeMeshQuality(const Mesh& mesh);

}

#endif // MESH_QUALITY_HPP

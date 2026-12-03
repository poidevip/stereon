
#ifndef MESH_SMOOTHING_HPP
#define MESH_SMOOTHING_HPP

#include <stereon/geometry/mesh.hpp>
#include <stereon/geometry/mesh_topology.hpp>

namespace stereon {

/**
 * @brief Stores the configuration parameters for mesh smoothing algorithms.
 *
 * Defines the number of smoothing iterations, the smoothing coefficients,
 * and whether boundary vertices should remain fixed during smoothing.
 */
struct SmoothingSettings {
    /// @brief Number of smoothing iterations to perform.
    int iterations = 10;

    /// @brief Positive smoothing coefficient used by the smoothing algorithms.
    float lambda = 0.5f;

    /// @brief Negative smoothing coefficient used by Taubin smoothing.
    float mu = -0.53f;

    /// @brief Whether boundary vertices should remain fixed during smoothing.
    bool preserveBoundary = true;
};

/**
 * @brief Applies Laplacian smoothing to a mesh.
 *
 * Iteratively updates vertex positions by moving them towards
 * the average positions of their neighboring vertices.
 *
 * Uses precomputed mesh topology information to efficiently
 * access vertex neighborhoods.
 *
 * @param mesh Mesh whose vertex positions will be updated.
 * @param topology Precomputed topology information of the mesh.
 * @param settings Configuration parameters controlling the smoothing
 *        operation, including the number of iterations and boundary
 *        preservation.
 *
 * @note The mesh is modified in place.
 */
void laplacianSmooth(
    Mesh& mesh,
    const MeshTopology& topology,
    const SmoothingSettings& settings
);

/**
 * @brief Applies Taubin smoothing to a mesh.
 *
 * Performs a two-step smoothing process using alternating
 * positive and negative smoothing coefficients to reduce
 * surface noise while limiting mesh shrinkage.
 *
 * Uses the lambda and mu coefficients defined in SmoothingSettings
 * and precomputed mesh topology information.
 *
 * @param mesh Mesh whose vertex positions will be updated.
 * @param topology Precomputed topology information of the mesh.
 * @param settings Configuration parameters controlling the smoothing
 *        operation, including the number of iterations, lambda and mu
 *        coefficients, and boundary preservation.
 *
 * @note The mesh is modified in place.
 */
void taubinSmooth(
    Mesh& mesh,
    const MeshTopology& topology,
    const SmoothingSettings& settings
);

}

#endif // MESH_SMOOTHING_HPP

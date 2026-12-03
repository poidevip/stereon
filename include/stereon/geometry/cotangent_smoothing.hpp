
#ifndef COTANGENT_SMOOTHING_HPP
#define COTANGENT_SMOOTHING_HPP

#include <stereon/geometry/Mesh.hpp>
#include <stereon/geometry/Mesh_Smoothing.hpp>

namespace stereon {

/**
 * @brief Applies cotangent-weighted Laplacian smoothing to a mesh.
 *
 * Smooths the mesh by updating vertex positions using a Laplacian
 * operator whose weights are derived from the cotangents of angles
 * opposite each edge.
 *
 * Uses precomputed mesh topology information to access vertex
 * neighborhoods and applies the smoothing parameters provided
 * in the settings.
 *
 * @param mesh Mesh whose vertex positions will be updated.
 * @param topology Precomputed topology information of the mesh.
 * @param settings Configuration parameters controlling the smoothing
 *        operation, including the number of iterations and boundary
 *        preservation settings.
 *
 * @note The mesh is modified in place.
 */
void cotangentSmooth(
    Mesh& mesh,
    const MeshTopology& topology,
    const SmoothingSettings& settings
);

}

#endif // COTANGENT_SMOOTHING_HPP

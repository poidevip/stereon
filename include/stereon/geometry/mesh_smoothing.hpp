#ifndef MESH_SMOOTHING_HPP
#define MESH_SMOOTHING_HPP

#include <stereon/geometry/mesh.hpp>
#include <stereon/geometry/mesh_topology.hpp>

namespace stereon {

struct SmoothingSettings {
    int iterations = 10;

    float lambda = 0.5f;
    float mu = -0.53f;

    bool preserveBoundary = true;
};

void laplacianSmooth(
    Mesh& mesh,
    const MeshTopology& topology,
    const SmoothingSettings& settings
);

void taubinSmooth(
    Mesh& mesh,
    const MeshTopology& topology,
    const SmoothingSettings& settings
);

}

#endif // MESH_SMOOTHING_HPP
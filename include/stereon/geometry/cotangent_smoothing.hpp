#ifndef COTANGENT_SMOOTHING_HPP
#define COTANGENT_SMOOTHING_HPP

#include <stereon/geometry/Mesh.hpp>
#include <stereon/geometry/Mesh_Smoothing.hpp>

namespace stereon {

void cotangentSmooth(
    Mesh& mesh,
    const MeshTopology& topology,
    const SmoothingSettings& settings
);

}

#endif // COTANGENT_SMOOTHING_HPP
#ifndef MESH_VALIDATION_HPP
#define MESH_VALIDATION_HPP

#include "stereon/geometry/Mesh.hpp"

namespace stereon {

struct MeshValidationReport {
    int nonFiniteVertices = 0;
    int degenerateTriangles = 0;
    int repeatedIndexTriangles = 0;

    bool isValid() const noexcept;
};

MeshValidationReport validateMesh(const Mesh& mesh);

}

#endif // MESH_VALIDATION_HPP
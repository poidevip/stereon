#ifndef MESH_TOPOLOGY_HPP
#define MESH_TOPOLOGY_HPP

#include "stereon/geometry/Mesh.hpp"

#include <vector>

namespace stereon {

class MeshTopology {
    public:
    explicit MeshTopology(const Mesh& mesh);

    const std::vector<std::vector<int>>& getVertexNeighbors() const noexcept;

    int getBoundaryEdgeCount() const noexcept;
    int getNonManifoldEdgeCount() const noexcept;
    int getConnectedComponentCount() const noexcept;

    bool isBoundaryVertex(int index) const;

    private:
    void build(const Mesh& mesh);
    void computeConnectedComponents();

    std::vector<std::vector<int>> vertexNeighbors {};

    int boundaryEdgeCount = 0;
    int nonManifoldEdgeCount = 0;
    int connectedComponentCount = 0;

    std::vector<bool> boundaryVertices;
};

}

#endif // MESH_TOPOLOGY_HPP
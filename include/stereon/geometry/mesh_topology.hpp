
#ifndef MESH_TOPOLOGY_HPP
#define MESH_TOPOLOGY_HPP

#include "stereon/geometry/Mesh.hpp"

#include <vector>

namespace stereon {

/**
 * @brief Represents the topological structure of a mesh.
 *
 * Stores connectivity information about mesh vertices and edges,
 * including vertex neighborhoods, boundary edges, non-manifold edges,
 * and connected components.
 *
 * The topology is computed from an input mesh and can be reused
 * by other geometry processing algorithms without repeatedly
 * traversing the mesh connectivity.
 */
class MeshTopology {
    public:

    /**
     * @brief Constructs the topology of a mesh.
     *
     * Builds the vertex neighborhood information and computes
     * boundary edges, non-manifold edges, and connected components.
     *
     * @param mesh Input mesh used to construct the topology.
     */
    explicit MeshTopology(const Mesh& mesh);

    /**
     * @brief Gets the neighboring vertices of every vertex.
     *
     * Each entry contains the indices of the vertices directly
     * connected to the corresponding vertex by an edge.
     *
     * @return Constant reference to the vertex neighborhood lists.
     */
    const std::vector<std::vector<int>>& getVertexNeighbors() const noexcept;

    /**
     * @brief Gets the number of boundary edges in the mesh.
     *
     * Boundary edges are edges belonging to exactly one face.
     *
     * @return Number of boundary edges.
     */
    int getBoundaryEdgeCount() const noexcept;

    /**
     * @brief Gets the number of non-manifold edges in the mesh.
     *
     * Non-manifold edges are edges shared by more than two faces.
     *
     * @return Number of non-manifold edges.
     */
    int getNonManifoldEdgeCount() const noexcept;

    /**
     * @brief Gets the number of connected components in the mesh.
     *
     * A connected component is a group of vertices connected
     * through mesh edges.
     *
     * @return Number of connected components.
     */
    int getConnectedComponentCount() const noexcept;

    /**
     * @brief Checks whether a vertex belongs to the mesh boundary.
     *
     * @param index Index of the vertex to check.
     *
     * @return True if the vertex is a boundary vertex,
     *         false otherwise.
     */
    bool isBoundaryVertex(int index) const;

    private:

    /**
     * @brief Builds the mesh connectivity information.
     *
     * Computes vertex neighborhoods and identifies boundary
     * and non-manifold edges from the mesh geometry.
     *
     * @param mesh Input mesh used to construct the topology.
     */
    void build(const Mesh& mesh);

    /**
     * @brief Computes the number of connected components.
     *
     * Analyzes the vertex connectivity to identify independent
     * groups of connected vertices.
     */
    void computeConnectedComponents();

    /// @brief Lists of neighboring vertices for each mesh vertex.
    std::vector<std::vector<int>> vertexNeighbors {};

    /// @brief Number of edges belonging to exactly one face.
    int boundaryEdgeCount = 0;

    /// @brief Number of edges shared by more than two faces.
    int nonManifoldEdgeCount = 0;

    /// @brief Number of connected components in the mesh.
    int connectedComponentCount = 0;

    /// @brief Flags indicating whether each vertex belongs to the boundary.
    std::vector<bool> boundaryVertices;
};

}

#endif // MESH_TOPOLOGY_HPP

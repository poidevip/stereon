
#ifndef COTANGENT_WEIGHTS_HPP
#define COTANGENT_WEIGHTS_HPP

#include <stereon/geometry/mesh.hpp>

#include <vector>

namespace stereon {

/**
 * @brief Stores cotangent weights and vertex neighborhood information.
 *
 * Represents the weighted adjacency information of a mesh using
 * a compressed sparse row (CSR) representation.
 *
 * The offsets array defines the ranges of neighboring vertices
 * and their corresponding cotangent weights. This allows efficient
 * access to the weighted neighborhood of each vertex.
 */
class CotangentWeights {
    private:

    /// @brief Offsets delimiting the neighbor range of each vertex.
    std::vector<int> offsets;

    /// @brief Indices of neighboring vertices stored consecutively.
    std::vector<int> neighbors;

    /// @brief Cotangent weights associated with the corresponding neighbors.
    std::vector<float> weights;

    public:

    /**
     * @brief Constructs cotangent weights from a mesh.
     *
     * Computes the cotangent weights associated with mesh edges
     * and stores the vertex neighborhood information.
     *
     * @param mesh Input mesh used to compute the cotangent weights.
     */
    explicit CotangentWeights(const Mesh& mesh);

    /**
     * @brief Gets the starting index of a vertex's neighbor range.
     *
     * @param vertex Index of the vertex.
     *
     * @return Starting index of the vertex's neighbors in the
     *         internal neighbor and weight arrays.
     */
    int getNeighborStart(int vertex) const;

    /**
     * @brief Gets the ending index of a vertex's neighbor range.
     *
     * @param vertex Index of the vertex.
     *
     * @return Ending index (exclusive) of the vertex's neighbors
     *         in the internal neighbor and weight arrays.
     */
    int getNeighborEnd(int vertex) const;

    /**
     * @brief Gets the neighboring vertex at a given index.
     *
     * @param index Index in the internal neighbor array.
     *
     * @return Index of the corresponding neighboring vertex.
     */
    int getNeighbor(int index) const;

    /**
     * @brief Gets the cotangent weight at a given index.
     *
     * @param index Index in the internal weight array.
     *
     * @return Cotangent weight associated with the corresponding neighbor.
     */
    float getWeight(int index) const;

    /**
     * @brief Gets the number of vertices represented by the structure.
     *
     * @return Number of vertices in the mesh.
     */
    int getVertexCount() const;
};

}

#endif // COTANGENT_WEIGHTS_HPP

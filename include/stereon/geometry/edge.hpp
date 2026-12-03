
#ifndef EDGE_HPP
#define EDGE_HPP

#include <algorithm>
#include <functional>

namespace stereon {

/**
 * @brief Represents an undirected edge connecting two vertices.
 *
 * Stores the indices of the two vertices forming an edge.
 * The vertex indices are always sorted in ascending order to ensure
 * that edges connecting the same pair of vertices have an identical
 * representation, regardless of their construction order.
 */
struct Edge {
    /// @brief Index of the vertex with the smaller index.
    int v0 {};

    /// @brief Index of the vertex with the larger index.
    int v1 {};

    /**
     * @brief Constructs an edge from two vertex indices.
     *
     * The indices are automatically sorted so that v0 is always
     * less than or equal to v1.
     *
     * @param a Index of the first vertex.
     * @param b Index of the second vertex.
     */
    Edge(int a, int b)
        : v0(std::min(a, b)),
          v1(std::max(a, b)) {
    }

    /**
     * @brief Compares two edges for equality.
     *
     * Two edges are considered equal if they connect the same
     * pair of vertices.
     *
     * @param other Edge to compare with.
     *
     * @return True if both edges connect the same vertices,
     *         false otherwise.
     */
    bool operator==(const Edge& other) const noexcept {
        return v0 == other.v0 && v1 == other.v1;
    }
};

/**
 * @brief Hash function for Edge objects.
 *
 * Combines the hash values of the two vertex indices to produce
 * a hash suitable for storing Edge objects in hash-based containers,
 * such as std::unordered_set and std::unordered_map.
 */
struct EdgeHash {

    /**
     * @brief Computes the hash value of an edge.
     *
     * Combines the hash values of both vertex indices using
     * a bitwise XOR operation and a bit shift.
     *
     * @param edge Edge to hash.
     *
     * @return Hash value representing the edge.
     */
    size_t operator()(const Edge& edge) const noexcept {
        const size_t h1 = std::hash<int>{}(edge.v0);
        const size_t h2 = std::hash<int>{}(edge.v1);

        return h1 ^ (h2 << 1);
    }
};

}

#endif // EDGE_HPP

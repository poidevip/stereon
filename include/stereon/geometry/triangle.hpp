
#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

namespace stereon {

/**
 * @brief Represents a triangular face defined by three vertex indices.
 *
 * Stores the indices of the three vertices forming a triangle
 * in a mesh. The indices reference vertices in the mesh's
 * vertex collection.
 */
struct Triangle {
    /// @brief Index of the first vertex of the triangle.
    int v0 {};

    /// @brief Index of the second vertex of the triangle.
    int v1 {};

    /// @brief Index of the third vertex of the triangle.
    int v2 {};
};

}

#endif // TRIANGLE_HPP

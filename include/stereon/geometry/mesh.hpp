
#ifndef MESH_HPP
#define MESH_HPP

#include <stereon/geometry/triangle.hpp>

#include <glm/glm.hpp>

#include <vector>

namespace stereon {

/**
 * @brief Represents a triangular mesh in three-dimensional space.
 *
 * Stores the geometric representation of a mesh using a collection
 * of vertices and triangles.
 *
 * Provides methods to add, modify, and remove mesh elements, as well
 * as access to vertex positions, triangle data, and element counts.
 */
class Mesh {
    public:

    /**
     * @brief Adds a vertex to the mesh.
     *
     * Appends the specified vertex position to the mesh.
     *
     * @param position Position of the vertex in three-dimensional space.
     *
     * @return Index of the newly added vertex.
     */
    int addVertex(const glm::vec3& position);

    /**
     * @brief Updates the position of an existing vertex.
     *
     * @param index Index of the vertex to modify.
     * @param position New position of the vertex in three-dimensional space.
     */
    void setVertex(int index, const glm::vec3& position);

    /**
     * @brief Adds a triangle to the mesh.
     *
     * Appends the specified triangle to the mesh's triangle collection.
     *
     * @param triangle Triangle to add to the mesh.
     */
    void addTriangle(const Triangle& triangle);

    /**
     * @brief Removes a triangle from the mesh.
     *
     * Removes the triangle at the specified index.
     *
     * @param index Index of the triangle to remove.
     */
    void removeTriangle(int index);

    /**
     * @brief Gets a vertex by its index.
     *
     * @param index Index of the requested vertex.
     *
     * @return Constant reference to the vertex position.
     */
    const glm::vec3& getVertex(int index) const;

    /**
     * @brief Gets a triangle by its index.
     *
     * @param index Index of the requested triangle.
     *
     * @return Constant reference to the triangle.
     */
    const Triangle& getTriangle(int index) const;

    /**
     * @brief Gets all vertex positions stored in the mesh.
     *
     * @return Constant reference to the vertex collection.
     */
    const std::vector<glm::vec3>& getVertices() const noexcept;

    /**
     * @brief Gets all triangles stored in the mesh.
     *
     * @return Constant reference to the triangle collection.
     */
    const std::vector<Triangle>& getTriangles() const noexcept;

    /**
     * @brief Gets the number of vertices in the mesh.
     *
     * @return Total number of vertices.
     */
    int getVertexCount() const noexcept;

    /**
     * @brief Gets the number of triangles in the mesh.
     *
     * @return Total number of triangles.
     */
    int getTriangleCount() const noexcept;

    private:

    /// @brief Collection of vertex positions defining the mesh geometry.
    std::vector<glm::vec3> vertices {};

    /// @brief Collection of triangles referencing the mesh vertices.
    std::vector<Triangle> triangles {};
};

}

#endif // MESH_HPP

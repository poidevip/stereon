#ifndef MESH_HPP
#define MESH_HPP

#include <stereon/geometry/triangle.hpp>

#include <glm/glm.hpp>

#include <vector>

namespace stereon {

class Mesh {
    public:
    int addVertex(const glm::vec3& position);
    void setVertex(int index, const glm::vec3& position);

    void addTriangle(const Triangle& triangle);
    void removeTriangle(int index);

    const glm::vec3& getVertex(int index) const;
    const Triangle& getTriangle(int index) const;

    const std::vector<glm::vec3>& getVertices() const noexcept;
    const std::vector<Triangle>& getTriangles() const noexcept;

    int getVertexCount() const noexcept;
    int getTriangleCount() const noexcept;

    private:
    void invalidateDerivedData() noexcept;

    std::vector<glm::vec3> vertices {};
    std::vector<Triangle> triangles {};

    std::vector<glm::vec3> faceNormals {};
    std::vector<glm::vec3> vertexNormals {};
};

}

#endif // MESH_HPP
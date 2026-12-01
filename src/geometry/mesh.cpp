#include <stereon/geometry/Mesh.hpp>

#include <stdexcept>

namespace stereon {

int Mesh::addVertex(const glm::vec3& position) {
    if (vertices.size() >= INT_MAX) {
        throw std::length_error("Maximum vertex count exceeded");
    }

    vertices.push_back(position);
    invalidateDerivedData();

    return static_cast<int>(vertices.size() - 1);
}

void Mesh::setVertex(int index, const glm::vec3& position) {
    if (index >= vertices.size()) {
        throw std::out_of_range("Invalid vertex index");
    }

    vertices[index] = position;
    invalidateDerivedData();
}

void Mesh::addTriangle(const Triangle& triangle) {
    if (
        triangle.v0 >= vertices.size() 
        || triangle.v1 >= vertices.size()
        || triangle.v2 >= vertices.size()
    ) {
        throw std::out_of_range("Triangle references invalid vertex");
    }

    triangles.push_back(triangle);
    invalidateDerivedData();
}

void Mesh::removeTriangle(int index) {
    if (index >= triangles.size()) {
        throw std::out_of_range("Invalid triangle index");
    }

    triangles.erase(triangles.begin() + index);
    invalidateDerivedData();
}

const glm::vec3& Mesh::getVertex(int index) const {
    return vertices.at(index);
}

const Triangle& Mesh::getTriangle(int index) const {
    return triangles.at(index);
}

const std::vector<glm::vec3>& Mesh::getVertices() const noexcept {
    return vertices;
}

const std::vector<Triangle>& Mesh::getTriangles() const noexcept {
    return triangles;
}

int Mesh::getVertexCount() const noexcept {
    return static_cast<int>(vertices.size());
}

int Mesh::getTriangleCount() const noexcept {
    return static_cast<int>(triangles.size());
}

void Mesh::invalidateDerivedData() noexcept {
    faceNormals.clear();
    vertexNormals.clear();
}

}
#include <stereon/io/obj_loader.hpp>

#include <tiny_obj_loader.h>

#include <stdexcept>
#include <string>

namespace stereon {

Mesh OBJLoader::load(const std::string& filepath) {
    tinyobj::ObjReaderConfig config {};
    config.triangulate = true;

    tinyobj::ObjReader reader {};

    if (!reader.ParseFromFile(filepath, config)) {
        throw std::runtime_error(
            "Failed to load OBJ: " + reader.Error()
        );
    }

    const auto& attrib = reader.GetAttrib();
    const auto& shapes = reader.GetShapes();

    Mesh mesh {};

    // Import vertices.
    for (size_t i = 0; i < attrib.vertices.size(); i += 3) {
        mesh.addVertex({
            attrib.vertices[i],
            attrib.vertices[i + 1],
            attrib.vertices[i + 2]
        });
    }

    // Import faces.
    for (const auto& shape : shapes) {
        size_t indexOffset = 0;

        for (const auto faceVertexCount : shape.mesh.num_face_vertices) {
            if (faceVertexCount < 3) {
                throw std::runtime_error("Invalid OBJ face");
            }

            const auto& indices = shape.mesh.indices;

            // Triangulate using a triangle fan.
            const int v0 = indices[indexOffset].vertex_index;

            for (int i = 1; i + 1 < faceVertexCount; ++i) {
                const int v1 = indices[indexOffset + i].vertex_index;
                const int v2 = indices[indexOffset + i + 1].vertex_index;

                if (v0 < 0 || v1 < 0 || v2 < 0) {
                    throw std::runtime_error(
                        "OBJ face references an invalid vertex"
                    );
                }

                mesh.addTriangle({v0, v1, v2});
            }

            indexOffset += faceVertexCount;
        }
    }

    return mesh;
}

}
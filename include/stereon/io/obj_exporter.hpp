
#ifndef OBJ_EXPORTER_HPP
#define OBJ_EXPORTER_HPP

#include <stereon/geometry/mesh.hpp>

#include <string>

namespace stereon {

/**
 * @brief Exports a mesh to the Wavefront OBJ file format.
 *
 * Provides functionality to save a mesh, including its vertices
 * and triangular faces, to an OBJ file.
 *
 * This class uses a static method and does not require
 * instantiation.
 */
class OBJExporter {
    public:

    /**
     * @brief Saves a mesh to a Wavefront OBJ file.
     *
     * Exports the vertex positions and triangle definitions
     * of the provided mesh to the specified file.
     *
     * @param mesh Mesh to export.
     * @param filepath Path to the output OBJ file.
     */
    static void save(const Mesh& mesh, const std::string& filepath);
};

}

#endif // OBJ_EXPORTER_HPP


#ifndef OBJ_LOADER_HPP
#define OBJ_LOADER_HPP

#include <stereon/geometry/Mesh.hpp>

#include <string>

namespace stereon {

/**
 * @brief Loads a mesh from a Wavefront OBJ file.
 *
 * Provides functionality to read vertex positions and face
 * definitions from an OBJ file and construct the corresponding
 * mesh representation.
 *
 * This class uses a static method and does not require
 * instantiation.
 */
class OBJLoader {
    public:

    /**
     * @brief Loads a mesh from the specified OBJ file.
     *
     * Reads the geometry data contained in the file and constructs
     * a Mesh object containing the parsed vertices and triangles.
     *
     * @param filepath Path to the input OBJ file.
     *
     * @return Mesh object containing the loaded geometry.
     *
     * @throws std::runtime_error If the file cannot be opened
     *         or its contents cannot be processed.
     */
    static Mesh load(const std::string& filepath);
};

}

#endif // OBJ_LOADER_HPP

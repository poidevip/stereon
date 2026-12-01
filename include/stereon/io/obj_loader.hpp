#ifndef OBJ_LOADER_HPP
#define OBJ_LOADER_HPP

#include <stereon/geometry/Mesh.hpp>

#include <string>

namespace stereon {

class OBJLoader {
    public:
    static Mesh load(const std::string& filepath);
};

}

#endif // OBJ_LOADER_HPP
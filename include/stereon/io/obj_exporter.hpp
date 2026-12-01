#ifndef OBJ_EXPORTER_HPP
#define OBJ_EXPORTER_HPP

#include <stereon/geometry/mesh.hpp>

#include <string>

namespace stereon {

class OBJExporter {
    public:
    static void save(const Mesh& mesh, const std::string& filepath);
};

}

#endif // OBJ_EXPORTER_HPP
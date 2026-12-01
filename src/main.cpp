#include <stereon/io/obj_loader.hpp>
#include <stereon/geometry/mesh_validation.hpp>

#include <iostream>
#include <iomanip>
#include <exception>

using namespace stereon;

static void printUsage() {
    std::cout << "Stereon - Geometry Processing Toolkit\n\n"
              << "Usage:\n"
              << "  stereon_cli info <file.obj>\n"
              << "  stereon_cli validate <file.obj>\n";
}

static void printInfo(const Mesh& mesh) {
    std::cout << "\nMesh information\n"
              << "----------------\n";

    std::cout << "Vertices:  " << mesh.getVertexCount() << '\n';
    std::cout << "Triangles: " << mesh.getTriangleCount() << '\n';
}

static void printValidation(const MeshValidationReport& report) {
    std::cout << "\nValidation report\n"
              << "-----------------\n";

    std::cout << "Non-finite vertices:       "
              << report.nonFiniteVertices << '\n';

    std::cout << "Degenerate triangles:      "
              << report.degenerateTriangles << '\n';

    std::cout << "Repeated-index triangles:  "
              << report.repeatedIndexTriangles << '\n';

    std::cout << "\nResult: "
              << (report.isValid() ? "VALID" : "INVALID")
              << '\n';
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printUsage();
        return 1;
    }

    const std::string command = argv[1];
    const std::string filepath = argv[2];

    try {
        Mesh mesh = OBJLoader::load(filepath);

        if (command == "info") {
            printInfo(mesh);
        }
        else if (command == "validate") {
            const auto report = validateMesh(mesh);
            printValidation(report);

            if (!report.isValid()) {
                return 2;
            }
        }
        else {
            printUsage();
            return 1;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
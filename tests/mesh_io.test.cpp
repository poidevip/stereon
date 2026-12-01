#include <catch2/catch_test_macros.hpp>

#include <stereon/io/obj_loader.hpp>
#include <stereon/io/obj_exporter.hpp>

#include <filesystem>

using namespace stereon;

TEST_CASE("OBJ export and import preserve geometry") {
    const auto filepath =
        std::filesystem::temp_directory_path() / "stereon_test.obj";

    Mesh original;

    original.addVertex({0.0f, 0.0f, 0.0f});
    original.addVertex({1.0f, 0.0f, 0.0f});
    original.addVertex({0.0f, 1.0f, 0.0f});

    original.addTriangle({0, 1, 2});

    OBJExporter::save(original, filepath.string());

    const Mesh loaded = OBJLoader::load(filepath.string());

    REQUIRE(loaded.getVertexCount() == 3);
    REQUIRE(loaded.getTriangleCount() == 1);

    REQUIRE(loaded.getVertex(0) == glm::vec3(0, 0, 0));
    REQUIRE(loaded.getVertex(1) == glm::vec3(1, 0, 0));
    REQUIRE(loaded.getVertex(2) == glm::vec3(0, 1, 0));

    const auto& triangle = loaded.getTriangle(0);

    REQUIRE(triangle.v0 == 0);
    REQUIRE(triangle.v1 == 1);
    REQUIRE(triangle.v2 == 2);

    std::filesystem::remove(filepath);
}
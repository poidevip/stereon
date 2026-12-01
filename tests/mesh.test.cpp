#include <stereon/geometry/mesh.hpp>
#include <stereon/geometry/mesh_validation.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace stereon;

TEST_CASE("Mesh stores indexed geometry") {
    Mesh mesh;

    mesh.addVertex({0.0f, 0.0f, 0.0f});
    mesh.addVertex({1.0f, 0.0f, 0.0f});
    mesh.addVertex({0.0f, 1.0f, 0.0f});

    mesh.addTriangle({0, 1, 2});

    REQUIRE(mesh.getVertexCount() == 3);
    REQUIRE(mesh.getTriangleCount() == 1);
}

TEST_CASE("Mesh rejects invalid triangle indices") {
    Mesh mesh;

    mesh.addVertex({0.0f, 0.0f, 0.0f});

    REQUIRE_THROWS_AS(
        mesh.addTriangle({0, 1, 2}),
        std::out_of_range
    );
}

TEST_CASE("Mesh supports triangle removal") {
    Mesh mesh;

    mesh.addVertex({0.0f, 0.0f, 0.0f});
    mesh.addVertex({1.0f, 0.0f, 0.0f});
    mesh.addVertex({0.0f, 1.0f, 0.0f});

    mesh.addTriangle({0, 1, 2});
    mesh.removeTriangle(0);

    REQUIRE(mesh.getTriangleCount() == 0);
}

TEST_CASE("Mesh validation detects degenerate triangles") {
    Mesh mesh;

    mesh.addVertex({0.0f, 0.0f, 0.0f});
    mesh.addVertex({1.0f, 0.0f, 0.0f});
    mesh.addVertex({2.0f, 0.0f, 0.0f});

    mesh.addTriangle({0, 1, 2});

    const auto report = validateMesh(mesh);

    REQUIRE_FALSE(report.isValid());
    REQUIRE(report.degenerateTriangles == 1);
}
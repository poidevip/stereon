#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <stereon/geometry/mesh_analysis.hpp>

using namespace stereon;

TEST_CASE("AABB computes bounds correctly") {
    Mesh mesh;

    mesh.addVertex({-1.0f, 2.0f, 0.0f});
    mesh.addVertex({3.0f, -2.0f, 5.0f});
    mesh.addVertex({0.0f, 1.0f, -3.0f});

    const auto result = analyzeMesh(mesh);

    REQUIRE(result.bounds.isValid());

    REQUIRE(result.bounds.getMin() == glm::vec3(-1.0f, -2.0f, -3.0f));
    REQUIRE(result.bounds.getMax() == glm::vec3(3.0f, 2.0f, 5.0f));

    REQUIRE(result.bounds.getCenter() == glm::vec3(1.0f, 0.0f, 1.0f));
}

TEST_CASE("Surface area of a single triangle") {
    Mesh mesh;

    mesh.addVertex({0.0f, 0.0f, 0.0f});
    mesh.addVertex({1.0f, 0.0f, 0.0f});
    mesh.addVertex({0.0f, 1.0f, 0.0f});

    mesh.addTriangle({0, 1, 2});

    const auto result = analyzeMesh(mesh);

    REQUIRE(result.surfaceArea == Catch::Approx(0.5));
}

TEST_CASE("Face normals are computed correctly") {
    Mesh mesh;

    mesh.addVertex({0.0f, 0.0f, 0.0f});
    mesh.addVertex({1.0f, 0.0f, 0.0f});
    mesh.addVertex({0.0f, 1.0f, 0.0f});

    mesh.addTriangle({0, 1, 2});

    const auto result = analyzeMesh(mesh);

    REQUIRE(result.faceNormals.size() == 1);

    REQUIRE(result.faceNormals[0] ==
            glm::vec3(0.0f, 0.0f, 1.0f));
}

TEST_CASE("Vertex normals are computed correctly") {
    Mesh mesh;

    mesh.addVertex({0.0f, 0.0f, 0.0f});
    mesh.addVertex({1.0f, 0.0f, 0.0f});
    mesh.addVertex({0.0f, 1.0f, 0.0f});

    mesh.addTriangle({0, 1, 2});

    const auto result = analyzeMesh(mesh);

    REQUIRE(result.vertexNormals.size() == 3);

    for (const auto& normal : result.vertexNormals) {
        REQUIRE(normal == glm::vec3(0.0f, 0.0f, 1.0f));
    }
}

TEST_CASE("Signed volume of a tetrahedron") {
    Mesh mesh;

    mesh.addVertex({0.0f, 0.0f, 0.0f});
    mesh.addVertex({1.0f, 0.0f, 0.0f});
    mesh.addVertex({0.0f, 1.0f, 0.0f});
    mesh.addVertex({0.0f, 0.0f, 1.0f});

    mesh.addTriangle({0, 2, 1});
    mesh.addTriangle({0, 1, 3});
    mesh.addTriangle({0, 3, 2});
    mesh.addTriangle({1, 2, 3});

    const auto result = analyzeMesh(mesh);

    REQUIRE(result.signedVolume == Catch::Approx(1.0 / 6.0));
}
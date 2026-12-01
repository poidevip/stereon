#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <stereon/geometry/mesh_quality.hpp>

using namespace stereon;

TEST_CASE("Equilateral triangle has ideal aspect ratio") {
    Mesh mesh;

    mesh.addVertex({0.0f, 0.0f, 0.0f});
    mesh.addVertex({1.0f, 0.0f, 0.0f});
    mesh.addVertex({0.5f, 0.8660254f, 0.0f});

    mesh.addTriangle({0, 1, 2});

    const auto report = analyzeMeshQuality(mesh);

    REQUIRE(report.isValid());
    REQUIRE(report.averageAspectRatio == Catch::Approx(1.0).margin(0.0001));
    REQUIRE(report.minAngle == Catch::Approx(60.0).margin(0.001));
    REQUIRE(report.maxAngle == Catch::Approx(60.0).margin(0.001));
}

TEST_CASE("Right triangle has correct angle range") {
    Mesh mesh;

    mesh.addVertex({0, 0, 0});
    mesh.addVertex({1, 0, 0});
    mesh.addVertex({0, 1, 0});

    mesh.addTriangle({0, 1, 2});

    const auto report = analyzeMeshQuality(mesh);

    REQUIRE(report.minAngle == Catch::Approx(45.0));
    REQUIRE(report.maxAngle == Catch::Approx(90.0));
}

TEST_CASE("Degenerate triangles are detected") {
    Mesh mesh;

    mesh.addVertex({0, 0, 0});
    mesh.addVertex({1, 0, 0});
    mesh.addVertex({2, 0, 0});

    mesh.addTriangle({0, 1, 2});

    const auto report = analyzeMeshQuality(mesh);

    REQUIRE_FALSE(report.isValid());
    REQUIRE(report.degenerateTriangles == 1);
}

TEST_CASE("Empty mesh has no triangle statistics") {
    Mesh mesh;

    const auto report = analyzeMeshQuality(mesh);

    REQUIRE(report.triangleCount == 0);
    REQUIRE(report.degenerateTriangles == 0);
}
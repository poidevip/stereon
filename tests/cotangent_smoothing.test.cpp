#include <catch2/catch_test_macros.hpp>

#include <stereon/geometry/cotangent_smoothing.hpp>

#include <stdexcept>

using namespace stereon;

static Mesh createTestGrid() {
    Mesh mesh;

    mesh.addVertex({0, 0, 0});
    mesh.addVertex({1, 0, 0});
    mesh.addVertex({2, 0, 0});

    mesh.addVertex({0, 1, 0});
    mesh.addVertex({1, 1, 1});
    mesh.addVertex({2, 1, 0});

    mesh.addVertex({0, 2, 0});
    mesh.addVertex({1, 2, 0});
    mesh.addVertex({2, 2, 0});

    mesh.addTriangle({0, 1, 4});
    mesh.addTriangle({0, 4, 3});
    mesh.addTriangle({1, 2, 5});
    mesh.addTriangle({1, 5, 4});
    mesh.addTriangle({3, 4, 7});
    mesh.addTriangle({3, 7, 6});
    mesh.addTriangle({4, 5, 8});
    mesh.addTriangle({4, 8, 7});

    return mesh;
}

TEST_CASE("Cotangent smoothing preserves boundary vertices") {
    Mesh mesh = createTestGrid();

    const auto original = mesh.getVertices();
    const MeshTopology topology(mesh);

    SmoothingSettings settings;
    settings.iterations = 3;

    cotangentSmooth(mesh, topology, settings);

    for (int i = 0; i < 9; ++i) {
        if (topology.isBoundaryVertex(i)) {
            REQUIRE(mesh.getVertex(i) == original[i]);
        }
    }
}

TEST_CASE("Cotangent smoothing reduces center height") {
    Mesh mesh = createTestGrid();

    const MeshTopology topology(mesh);

    SmoothingSettings settings;
    settings.iterations = 1;
    settings.lambda = 0.2f;
    settings.mu = -0.21f;

    const float originalHeight = mesh.getVertex(4).z;

    cotangentSmooth(mesh, topology, settings);

    REQUIRE(mesh.getVertex(4).z < originalHeight);
}

TEST_CASE("Cotangent smoothing rejects negative iterations") {
    Mesh mesh = createTestGrid();

    const MeshTopology topology(mesh);

    SmoothingSettings settings;
    settings.iterations = -1;

    REQUIRE_THROWS_AS(
        cotangentSmooth(mesh, topology, settings),
        std::invalid_argument
    );
}
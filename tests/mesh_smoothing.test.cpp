#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <stereon/geometry/mesh_smoothing.hpp>

using namespace stereon;

static Mesh createTestGrid() {
    Mesh mesh;

    // 3x3 grid, with a raised center vertex.
    mesh.addVertex({0, 0, 0});
    mesh.addVertex({1, 0, 0});
    mesh.addVertex({2, 0, 0});

    mesh.addVertex({0, 1, 0});
    mesh.addVertex({1, 1, 1});
    mesh.addVertex({2, 1, 0});

    mesh.addVertex({0, 2, 0});
    mesh.addVertex({1, 2, 0});
    mesh.addVertex({2, 2, 0});

    // Triangulate the grid.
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

TEST_CASE("Laplacian smoothing reduces geometric deviation") {
    Mesh mesh = createTestGrid();

    MeshTopology topology(mesh);

    SmoothingSettings settings;
    settings.iterations = 1;
    settings.lambda = 0.5f;

    laplacianSmooth(mesh, topology, settings);

    REQUIRE(mesh.getVertex(4).z == Catch::Approx(0.5f));
}

TEST_CASE("Smoothing preserves boundary vertices") {
    Mesh mesh = createTestGrid();

    const auto originalVertices = mesh.getVertices();

    MeshTopology topology(mesh);

    SmoothingSettings settings;
    settings.iterations = 5;
    settings.preserveBoundary = true;

    laplacianSmooth(mesh, topology, settings);

    for (int i = 0; i < 9; ++i) {
        if (topology.isBoundaryVertex(i)) {
            REQUIRE(mesh.getVertex(i) == originalVertices[i]);
        }
    }
}

TEST_CASE("Taubin smoothing preserves boundary vertices") {
    Mesh mesh = createTestGrid();

    const auto originalVertices = mesh.getVertices();

    MeshTopology topology(mesh);

    SmoothingSettings settings;
    settings.iterations = 5;

    taubinSmooth(mesh, topology, settings);

    for (int i = 0; i < 9; ++i) {
        if (topology.isBoundaryVertex(i)) {
            REQUIRE(mesh.getVertex(i) == originalVertices[i]);
        }
    }
}

TEST_CASE("Zero smoothing iterations leave the mesh unchanged") {
    Mesh mesh = createTestGrid();

    const auto originalVertices = mesh.getVertices();

    MeshTopology topology(mesh);

    SmoothingSettings settings;
    settings.iterations = 0;

    laplacianSmooth(mesh, topology, settings);

    REQUIRE(mesh.getVertices() == originalVertices);
}

TEST_CASE("Negative smoothing iterations are rejected") {
    Mesh mesh = createTestGrid();

    MeshTopology topology(mesh);

    SmoothingSettings settings;
    settings.iterations = -1;

    REQUIRE_THROWS_AS(
        laplacianSmooth(mesh, topology, settings),
        std::invalid_argument
    );
}
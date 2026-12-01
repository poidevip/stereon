#include <catch2/catch_test_macros.hpp>

#include <stereon/geometry/mesh_topology.hpp>

using namespace stereon;

TEST_CASE("Single triangle has three boundary edges") {
    Mesh mesh;

    mesh.addVertex({0, 0, 0});
    mesh.addVertex({1, 0, 0});
    mesh.addVertex({0, 1, 0});

    mesh.addTriangle({0, 1, 2});

    MeshTopology topology(mesh);

    REQUIRE(topology.getBoundaryEdgeCount() == 3);
    REQUIRE(topology.getNonManifoldEdgeCount() == 0);
    REQUIRE(topology.getConnectedComponentCount() == 1);
}

TEST_CASE("Two triangles forming a square have four boundary edges") {
    Mesh mesh;

    mesh.addVertex({0, 0, 0});
    mesh.addVertex({1, 0, 0});
    mesh.addVertex({1, 1, 0});
    mesh.addVertex({0, 1, 0});

    mesh.addTriangle({0, 1, 2});
    mesh.addTriangle({0, 2, 3});

    MeshTopology topology(mesh);

    REQUIRE(topology.getBoundaryEdgeCount() == 4);
    REQUIRE(topology.getNonManifoldEdgeCount() == 0);
    REQUIRE(topology.getConnectedComponentCount() == 1);
}

TEST_CASE("Closed tetrahedron has no boundary edges") {
    Mesh mesh;

    mesh.addVertex({0, 0, 0});
    mesh.addVertex({1, 0, 0});
    mesh.addVertex({0, 1, 0});
    mesh.addVertex({0, 0, 1});

    mesh.addTriangle({0, 2, 1});
    mesh.addTriangle({0, 1, 3});
    mesh.addTriangle({0, 3, 2});
    mesh.addTriangle({1, 2, 3});

    MeshTopology topology(mesh);

    REQUIRE(topology.getBoundaryEdgeCount() == 0);
    REQUIRE(topology.getNonManifoldEdgeCount() == 0);
    REQUIRE(topology.getConnectedComponentCount() == 1);
}

TEST_CASE("Disconnected triangles form separate components") {
    Mesh mesh;

    mesh.addVertex({0, 0, 0});
    mesh.addVertex({1, 0, 0});
    mesh.addVertex({0, 1, 0});

    mesh.addVertex({3, 0, 0});
    mesh.addVertex({4, 0, 0});
    mesh.addVertex({3, 1, 0});

    mesh.addTriangle({0, 1, 2});
    mesh.addTriangle({3, 4, 5});

    MeshTopology topology(mesh);

    REQUIRE(topology.getConnectedComponentCount() == 2);
}

TEST_CASE("Three triangles sharing an edge create a non-manifold edge") {
    Mesh mesh;

    mesh.addVertex({0, 0, 0});
    mesh.addVertex({1, 0, 0});
    mesh.addVertex({0, 1, 0});
    mesh.addVertex({0, -1, 0});
    mesh.addVertex({0, 0, 1});

    mesh.addTriangle({0, 1, 2});
    mesh.addTriangle({1, 0, 3});
    mesh.addTriangle({0, 1, 4});

    MeshTopology topology(mesh);

    REQUIRE(topology.getNonManifoldEdgeCount() == 1);
}

TEST_CASE("Isolated vertices count as connected components") {
    Mesh mesh;

    mesh.addVertex({0, 0, 0});
    mesh.addVertex({1, 0, 0});
    mesh.addVertex({0, 1, 0});
    mesh.addVertex({5, 5, 5});

    mesh.addTriangle({0, 1, 2});

    MeshTopology topology(mesh);

    REQUIRE(topology.getConnectedComponentCount() == 2);
}
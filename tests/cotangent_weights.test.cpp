#include <catch2/catch_test_macros.hpp>

#include <stereon/geometry/cotangent_weights.hpp>

using namespace stereon;

TEST_CASE("Cotangent weights build valid adjacency") {
    Mesh mesh;

    mesh.addVertex({0, 0, 0});
    mesh.addVertex({1, 0, 0});
    mesh.addVertex({0, 1, 0});

    mesh.addTriangle({0, 1, 2});

    const CotangentWeights weights(mesh);

    REQUIRE(weights.getVertexCount() == 3);

    for (int i = 0; i < 3; ++i) {
        const int start = weights.getNeighborStart(i);
        const int end = weights.getNeighborEnd(i);

        REQUIRE(end - start == 2);
    }
}

TEST_CASE("Cotangent weights are symmetric") {
    Mesh mesh;

    mesh.addVertex({0, 0, 0});
    mesh.addVertex({1, 0, 0});
    mesh.addVertex({0, 1, 0});

    mesh.addTriangle({0, 1, 2});

    const CotangentWeights weights(mesh);

    for (int i = 0; i < 3; ++i) {
        for (int j = weights.getNeighborStart(i);
             j < weights.getNeighborEnd(i);
             ++j) {

            const int neighbor = weights.getNeighbor(j);
            const float weight = weights.getWeight(j);

            bool foundReverseEdge = false;

            for (int k = weights.getNeighborStart(neighbor);
                 k < weights.getNeighborEnd(neighbor);
                 ++k) {

                if (weights.getNeighbor(k) == i) {
                    REQUIRE(weights.getWeight(k) == weight);
                    foundReverseEdge = true;
                    break;
                }
            }

            REQUIRE(foundReverseEdge);
        }
    }
}
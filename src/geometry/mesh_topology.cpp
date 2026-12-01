#include <stereon/geometry/mesh_topology.hpp>
#include <stereon/geometry/Edge.hpp>

#include <algorithm>
#include <queue>
#include <unordered_map>

namespace stereon {

MeshTopology::MeshTopology(const Mesh& mesh) {
    build(mesh);
}

const std::vector<std::vector<int>>&
MeshTopology::getVertexNeighbors() const noexcept {
    return vertexNeighbors;
}

int MeshTopology::getBoundaryEdgeCount() const noexcept {
    return boundaryEdgeCount;
}

int MeshTopology::getNonManifoldEdgeCount() const noexcept {
    return nonManifoldEdgeCount;
}

int MeshTopology::getConnectedComponentCount() const noexcept {
    return connectedComponentCount;
}

void MeshTopology::build(const Mesh& mesh) {
    const auto& vertices = mesh.getVertices();
    const auto& triangles = mesh.getTriangles();

    vertexNeighbors.resize(vertices.size());

    std::unordered_map<Edge, int, EdgeHash> edgeFaceCount;

    edgeFaceCount.reserve(triangles.size() * 3);

    for (const auto& triangle : triangles) {
        const int a = triangle.v0;
        const int b = triangle.v1;
        const int c = triangle.v2;

        // Build vertex adjacency.
        vertexNeighbors[a].push_back(b);
        vertexNeighbors[a].push_back(c);

        vertexNeighbors[b].push_back(a);
        vertexNeighbors[b].push_back(c);

        vertexNeighbors[c].push_back(a);
        vertexNeighbors[c].push_back(b);

        // Count face references per undirected edge.
        ++edgeFaceCount[Edge(a, b)];
        ++edgeFaceCount[Edge(b, c)];
        ++edgeFaceCount[Edge(c, a)];
    }

    // Remove duplicate neighbors.
    for (auto& neighbors : vertexNeighbors) {
        std::sort(neighbors.begin(), neighbors.end());

        neighbors.erase(
            std::unique(neighbors.begin(), neighbors.end()),
            neighbors.end()
        );
    }

    boundaryVertices.resize(vertices.size(), false);

    // Classify edges.
    for (const auto& [edge, faceCount] : edgeFaceCount) {
        if (faceCount == 1) {
            ++boundaryEdgeCount;

            boundaryVertices[edge.v0] = true;
            boundaryVertices[edge.v1] = true;
        }
        else if (faceCount > 2) {
            ++nonManifoldEdgeCount;
        }
    }

    computeConnectedComponents();
}

void MeshTopology::computeConnectedComponents() {
    std::vector<bool> visited(vertexNeighbors.size(), false);

    std::queue<int> queue;

    for (int i = 0; i < static_cast<int>(vertexNeighbors.size()); ++i) {
        if (visited[i]) {
            continue;
        }

        ++connectedComponentCount;

        visited[i] = true;
        queue.push(i);

        while (!queue.empty()) {
            const int current = queue.front();
            queue.pop();

            for (const int neighbor : vertexNeighbors[current]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    queue.push(neighbor);
                }
            }
        }
    }
}

bool MeshTopology::isBoundaryVertex(int index) const {
    return boundaryVertices.at(index);
}

}
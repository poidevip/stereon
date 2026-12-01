#ifndef EDGE_HPP
#define EDGE_HPP

#include <algorithm>
#include <functional>

namespace stereon {

struct Edge {
    int v0 {};
    int v1 {};

    Edge(int a, int b)
        : v0(std::min(a, b)),
          v1(std::max(a, b)) {
    }

    bool operator==(const Edge& other) const noexcept {
        return v0 == other.v0 && v1 == other.v1;
    }
};

struct EdgeHash {
    size_t operator()(const Edge& edge) const noexcept {
        const size_t h1 = std::hash<int>{}(edge.v0);
        const size_t h2 = std::hash<int>{}(edge.v1);

        return h1 ^ (h2 << 1);
    }
};

}

#endif // EDGE_HPP
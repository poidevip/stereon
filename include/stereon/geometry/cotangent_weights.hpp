#ifndef COTANGENT_WEIGHTS_HPP
#define COTANGENT_WEIGHTS_HPP

#include <stereon/geometry/mesh.hpp>

#include <vector>

namespace stereon {

class CotangentWeights {
    private:
    std::vector<int> offsets;
    std::vector<int> neighbors;
    std::vector<float> weights;

    public:
    explicit CotangentWeights(const Mesh& mesh);

    int getNeighborStart(int vertex) const;
    int getNeighborEnd(int vertex) const;

    int getNeighbor(int index) const;
    float getWeight(int index) const;

    int getVertexCount() const;
};

}

#endif // COTANGENT_WEIGHTS_HPP
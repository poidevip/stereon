#include "stereon/math/AABB.hpp"

#include <glm/common.hpp>

#include <limits>

namespace stereon {

// Using float since GLM uses floats too.
AABB::AABB()
    : min {std::numeric_limits<float>::max()},
      max {std::numeric_limits<float>::lowest()} {
}

void AABB::expand(const glm::vec3& point) {
    min = glm::min(min, point);
    max = glm::max(max, point);
    valid = true;
}

const glm::vec3& AABB::getMin() const noexcept {
    return min;
}

const glm::vec3& AABB::getMax() const noexcept {
    return max;
}

glm::vec3 AABB::getCenter() const noexcept {
    return valid ? (min + max) * 0.5f : glm::vec3(0.0f);
}

glm::vec3 AABB::getExtent() const noexcept {
    return valid ? max - min : glm::vec3(0.0f);
}

bool AABB::isValid() const noexcept {
    return valid;
}

}
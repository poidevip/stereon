#ifndef AABB_HPP
#define AABB_HPP

#include <glm/glm.hpp>

namespace stereon {

class AABB {
    public:
    AABB();

    void expand(const glm::vec3& point);

    const glm::vec3& getMin() const noexcept;
    const glm::vec3& getMax() const noexcept;

    glm::vec3 getCenter() const noexcept;
    glm::vec3 getExtent() const noexcept;

    bool isValid() const noexcept;

    private:
    glm::vec3 min;
    glm::vec3 max;
    bool valid = false;
};

}

#endif // AABB_HPP
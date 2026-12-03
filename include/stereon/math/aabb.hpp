
#ifndef AABB_HPP
#define AABB_HPP

#include <glm/glm.hpp>

namespace stereon {

/**
 * @brief Represents an axis-aligned bounding box in three-dimensional space.
 *
 * Stores the minimum and maximum coordinates defining a bounding box
 * whose faces are aligned with the coordinate axes.
 *
 * Provides methods to expand the bounding box, retrieve its geometric
 * properties, and check whether it contains valid bounds.
 */
class AABB {
    public:

    /**
     * @brief Constructs an empty axis-aligned bounding box.
     *
     * Initializes the bounding box in an invalid state until
     * a point is added.
     */
    AABB();

    /**
     * @brief Expands the bounding box to include a point.
     *
     * Updates the minimum and maximum coordinates if the specified
     * point lies outside the current bounding box.
     *
     * @param point Three-dimensional point to include in the bounding box.
     */
    void expand(const glm::vec3& point);

    /**
     * @brief Gets the minimum coordinates of the bounding box.
     *
     * @return Constant reference to the minimum corner of the bounding box.
     */
    const glm::vec3& getMin() const noexcept;

    /**
     * @brief Gets the maximum coordinates of the bounding box.
     *
     * @return Constant reference to the maximum corner of the bounding box.
     */
    const glm::vec3& getMax() const noexcept;

    /**
     * @brief Computes the center of the bounding box.
     *
     * @return Three-dimensional position at the center of the bounding box.
     */
    glm::vec3 getCenter() const noexcept;

    /**
     * @brief Computes the extent of the bounding box.
     *
     * The extent represents the size of the bounding box along
     * each coordinate axis.
     *
     * @return Three-dimensional vector representing the bounding box extent.
     */
    glm::vec3 getExtent() const noexcept;

    /**
     * @brief Checks whether the bounding box contains valid bounds.
     *
     * @return True if the bounding box has been initialized with
     *         at least one point, false otherwise.
     */
    bool isValid() const noexcept;

    private:

    /// @brief Minimum coordinates of the bounding box.
    glm::vec3 min;

    /// @brief Maximum coordinates of the bounding box.
    glm::vec3 max;

    /// @brief Indicates whether the bounding box contains valid bounds.
    bool valid = false;
};

}

#endif // AABB_HPP

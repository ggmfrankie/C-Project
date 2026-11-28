//
// Created by Stefan on 27.03.2026.
//

#pragma once
#include "../EngineDefines.hpp"
#include "PointMass.hpp"
#include "Utils/DataStorage/ArrayList.hpp"
#include <vector>

#include "Constrains/Spring.hpp"

namespace PhysixBox {
    class SoftBody2D {
        ggm::ArrayList<PointMass> mPoints{};
        ggm::ArrayList<Spring> mSprings{};

    public:
        SoftBody2D(const std::vector<PointMass>& points, const std::vector<Spring>& springs);
        explicit SoftBody2D(const std::vector<PointMass>& points);
        SoftBody2D() = default;

        template<typename... Args>
        void addPoint(Args&&... args) {
            mPoints.insert(std::forward<Args>(args)...);
        }

        template<typename... Args>
        void addSpring(Args&&... args) {
            mSprings.insert(std::forward<Args>(args)...);
        }

        void update(float dt);
        PointMass& getPointMass(ggm::u64 index);

        ggm::ArrayList<ggm::Vector2f> getPositions() const;

        ggm::ArrayList<PointMass>& getPoints();
        [[nodiscard]] const ggm::ArrayList<PointMass>& getPoints() const;
    };
}
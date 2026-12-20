#pragma once

#include "Game/World/Environment/Geology/StoneGenerator.hpp"

#include <glm/glm.hpp>
#include <algorithm>
#include <cmath>

namespace Archipelago
{
    struct BoulderShape
    {
        glm::vec2 center{0.0f};

        float radiusX = 0.0f;
        float radiusZ = 0.0f;

        float cosine = 1.0f;
        float sine = 0.0f;

        float bottom = 0.0f;
        float top = 0.0f;

        float broadRadius = 0.0f;

        static BoulderShape fromStone(
            const StoneInstance& stone)
        {
            BoulderShape result;

            const auto& p = stone.positionRadius;
            const auto& s = stone.proportionsAngle;

            result.center = glm::vec2(p.x, p.z);

            result.radiusX =
                std::max(0.05f, p.w * s.x);

            result.radiusZ =
                std::max(0.05f, p.w * s.z);

            result.cosine = std::cos(s.w);
            result.sine = std::sin(s.w);

            const float height = p.w * s.y;

            const float variation =
                stone.appearance.x * 63.81f;

            const float topLimit =
                0.82f +
                0.17f * std::sin(variation + 1.4f);

            result.top = p.y + height * topLimit;

            result.bottom =
                std::min(
                    stone.groundNormal.w,
                    p.y - height
                ) - 0.05f;

            result.broadRadius =
                std::max(
                    result.radiusX,
                    result.radiusZ
                );

            return result;
        }

        glm::vec2 local(
            const glm::vec2& world) const
        {
            const glm::vec2 d = world - center;

            return glm::vec2(
                cosine * d.x - sine * d.y,
                sine * d.x + cosine * d.y
            );
        }

        glm::vec2 worldDirection(
            const glm::vec2& v) const
        {
            return glm::vec2(
                cosine * v.x + sine * v.y,
                -sine * v.x + cosine * v.y
            );
        }

        bool contains(
            const glm::vec2& world,
            float padding = 0.0f) const
        {
            const glm::vec2 d = world - center;
            const float bound =
                broadRadius + padding;

            if (glm::dot(d, d) > bound * bound)
                return false;

            const glm::vec2 q = local(world);

            const float rx = radiusX + padding;
            const float rz = radiusZ + padding;

            const float x = q.x / rx;
            const float z = q.y / rz;

            return x * x + z * z < 1.0f;
        }

        bool pushOutside(
            glm::vec2& world,
            glm::vec2& velocity,
            float padding) const
        {
            const glm::vec2 d = world - center;

            const float bound =
                broadRadius + padding;

            if (glm::dot(d, d) >= bound * bound)
                return false;

            glm::vec2 q = local(world);

            const float rx = radiusX + padding;
            const float rz = radiusZ + padding;

            const float x = q.x / rx;
            const float z = q.y / rz;

            const float metric = x * x + z * z;

            if (metric >= 1.0f)
                return false;

            glm::vec2 contact;

            if (metric > 0.0000001f)
            {
                contact = q / std::sqrt(metric);
            }
            else
            {
                contact = glm::vec2(rx, 0.0f);
            }

            glm::vec2 normal(
                contact.x / (rx * rx),
                contact.y / (rz * rz)
            );

            normal = glm::normalize(
                worldDirection(normal)
            );

            world =
                center +
                worldDirection(contact) +
                normal * 0.001f;

            const float inward =
                glm::dot(velocity, normal);

            if (inward < 0.0f)
            {
                velocity -= normal * inward;
            }

            return true;
        }
    };
}

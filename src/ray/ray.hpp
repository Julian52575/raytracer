/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../vector3/vector3.hpp"

namespace RayTracer {
/**
 * @ingroup World
* @brief Holds 2 RayTracer::Vector3 : its origin and direction.
* @class Ray.
*/
    class Ray {
        public:
            Ray();
            Ray(Vector3 &_origin, Vector3 &_direction);
            ~Ray() = default;

        public:
            Vector3 at(double t);

        public:
            Vector3 origin;
            Vector3 direction;
    };
}

/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../AObject.hpp"

namespace RayTracer {
/**
* @brief A Sphere object ( herited from RayTracer::AObject )
* @class Sphere
* @ingroup Renderable_Objects
*/
    class Sphere: public AObject {
        public:
            Sphere(Vector3 position, double radius, std::shared_ptr<IMaterial> material);
            ~Sphere() = default;

        public:
            bool hits(Ray &ray, Interval ray_t, HitRecord &record);
    };
}

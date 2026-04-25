/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../ray/ray.hpp"
#include "transform.hpp"
#include "hitrecord.hpp"
#include "../utilities/interval/interval.hpp"
#include <cmath>

namespace RayTracer {
/**
* @defgroup Renderable_Objects
* @ingroup Renderable_Objects
* @brief Module related to renderable objects such as RayTracer::Sphere or RayTracer::Transform
*/
/**
* @ingroup Renderable_Objects
* @brief Interface for all renderable objects like RayTracer::Sphere or RayTracer::Doughnut
* @class IObject
*/
    class IObject {
        public:
            virtual bool hits(Ray &ray, Interval ray_t, HitRecord &record) = 0;
            virtual Transform &getTransform() = 0;
    };
}

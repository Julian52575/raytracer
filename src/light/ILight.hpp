/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../ray/ray.hpp"
#include "../object/transform.hpp"
#include "../object/hitrecord.hpp"
#include "../utilities/interval/interval.hpp"
#include <cmath>

namespace RayTracer {
    using Color = Vector3;

    class ILight {
        public:
            virtual void gatherLight(Ray &ray, double maxDistance, Color &lightDestination, int &lightCount, HitRecord &record) = 0;
            virtual Transform &getTransform() = 0;
    };
}

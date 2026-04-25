/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../object/hitrecord.hpp"

namespace RayTracer {
    using Color = Vector3;
    class HitRecord;
/**
* @defgroup Objects_Material
* @ingroup Objects_Material
* @brief Module related to objects material like RayTracer::Dielectric
*/
/**
* @brief Interface for all object material like RayTracer::Metal or RayTracer::Lambertian
* @ingroup Objects_Material
* @class IMaterial
*/
    class IMaterial {
        public:
            virtual ~IMaterial() = default;

        public:
            virtual void setEmission(Color &color, double intensity) = 0;
            virtual bool scatter(Ray &ray, HitRecord &record, Color &attenuation, Ray &scattered) const = 0;
            virtual Color getEmissionColor() const = 0;
            virtual double getEmissionIntensity() const = 0;
    };
}

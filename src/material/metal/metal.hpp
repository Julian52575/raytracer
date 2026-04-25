/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../AMaterial.hpp"
#include "../../vector3/vector3.hpp"

namespace RayTracer {
/**
* @brief Metal material type ( herited from RayTracer::AMaterial ).
* @class Metal
* @ingroup Objects_Material
*/
    class Metal: public AMaterial {
        public:
            Metal(Color &albedo, double reflectionStrength);
            ~Metal() = default;

        public:
            bool scatter(Ray &ray, HitRecord &record, Color &attenuation, Ray &scattered) const override;

        private:
            Color _albedo;
            double _reflectionStrength;
    };
}

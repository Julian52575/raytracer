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
* @brief Lambertian material type ( herited from RayTracer::AMaterial ).
* @class Lambertian
* @ingroup Objects_Material
*/
    class Lambertian: public AMaterial {
        public:
            Lambertian(Color &albedo);
            ~Lambertian() = default;

        public:
            bool scatter(Ray &ray, HitRecord &record, Color &attenuation, Ray &scattered) const override;

        private:
            Color _albedo;
    };
}

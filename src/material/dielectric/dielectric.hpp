/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../AMaterial.hpp"

namespace RayTracer {
/**
* @brief Dielectric material type ( herited from RayTracer::AMaterial ).
* @class Dielectric
* @ingroup Objects_Material
*/
    class Dielectric: public AMaterial {
        public:
            Dielectric(double refractionIndex, Color albedo);
            ~Dielectric() = default;

        public:
            bool scatter(Ray &ray, HitRecord &record, Color &attenuation, Ray &scattered) const override;

        private:
            static double reflectance(double cosine, double refractionIndex);

        private:
            double _refractionIndex;
            Color _albedo;
    };
}

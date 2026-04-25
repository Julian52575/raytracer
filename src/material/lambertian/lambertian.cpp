/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "lambertian.hpp"

namespace RayTracer {
    Lambertian::Lambertian(Color &albedo) : _albedo(albedo)
    {
        // ...
    }

    bool Lambertian::scatter(Ray &ray, HitRecord &record, Color &attenuation, Ray &scattered) const
    {
        (void) ray;

        Vector3 scatterDirection = record.normal + Vector3::randomUnitSphereVector();

        if (scatterDirection.nearZero())
            scatterDirection = record.normal;

        scattered = Ray(record.point, scatterDirection);
        attenuation = this->_albedo;

        return true;
    }
}

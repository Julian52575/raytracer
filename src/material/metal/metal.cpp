/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "metal.hpp"

namespace RayTracer {
    Metal::Metal(Color &albedo, double reflectionStrength) : _albedo(albedo)
    {
        this->_reflectionStrength = fmin(fmax(reflectionStrength, 0), 1);
        this->_reflectionStrength = 1.0f - this->_reflectionStrength;
    }

    bool Metal::scatter(Ray &ray, HitRecord &record, Color &attenuation, Ray &scattered) const
    {
        Vector3 reflected = Vector3::reflect(ray.direction, record.normal);

        reflected = Vector3::unitVector(reflected) + (Vector3::randomUnitSphereVector() * this->_reflectionStrength);
        scattered = Ray(record.point, reflected);
        attenuation = this->_albedo;

        return true;
    }
}

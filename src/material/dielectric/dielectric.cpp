/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "dielectric.hpp"

namespace RayTracer {
    Dielectric::Dielectric(double refractionIndex, Color albedo)
        : _refractionIndex(refractionIndex), _albedo(albedo)
    {
        // ...
    }

    double Dielectric::reflectance(double cosine, double refractionIndex)
    {
        double r0 = (1 - refractionIndex) / (1 + refractionIndex);

        r0 = r0 * r0;

        return r0 + (1 - r0) * pow((1 - cosine), 5);
    }

    bool Dielectric::scatter(Ray &ray, HitRecord &record, Color &attenuation, Ray &scattered) const
    {
        attenuation = _albedo;

        double ri = record.frontFace ? (1.0f / this->_refractionIndex) : this->_refractionIndex;
        Vector3 unitDirection = Vector3::unitVector(ray.direction);
        double cosTheta = fmin((unitDirection * -1).dot(record.normal), 1.0f);
        double sinTheta = sqrt(1.0f - cosTheta * cosTheta);
        bool cannotRefract = ri * sinTheta > 1.0f;
        Vector3 direction;

        if (cannotRefract || reflectance(cosTheta, ri) > randomDouble()) {
            direction = Vector3::reflect(unitDirection, record.normal);
        } else {
            direction = Vector3::refract(unitDirection, record.normal, ri);
        }

        scattered = Ray(record.point, direction);

        return true;
    }
}
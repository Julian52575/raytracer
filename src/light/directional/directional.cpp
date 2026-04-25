/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "directional.hpp"

namespace RayTracer {
    DirectionalLight::DirectionalLight()
    {
        // ...
    }

    DirectionalLight::DirectionalLight(Color _color, Vector3 _direction, double _intensity)
        : color(_color), direction(_direction), intensity(_intensity)
    {
        // ...
    }

    void DirectionalLight::gatherLight(Ray &ray, double maxDistance, Color &lightDestination, int &lightCount, HitRecord &record)
    {
        (void) maxDistance;
        (void) ray;
        (void) record;

        double coeff = -(record.normal.dot(this->direction));

        lightDestination += this->color * coeff * this->intensity;
        lightCount++;
    }
}

/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "spot.hpp"

namespace RayTracer {
    SpotLight::SpotLight()
    {
        // ...
    }

    SpotLight::SpotLight(double intensity, double radius, Vector3 position, Color color)
        : intensity(intensity), color(color)
    {
        Vector3 scale(1, 1, 1);
        Vector3 rotation;

        this->_transform = Transform(position, scale, rotation, radius);
    }

    void SpotLight::gatherLight(Ray &ray, double maxDistance, Color &lightDestination, int &lightCount, HitRecord &record)
    {
        double rayDistance = ray.origin.distanceTo(this->_transform.position);

        if (rayDistance > maxDistance)
            return;

        double dstHitToSource = this->_transform.position.distanceTo(record.point);

        if (dstHitToSource > this->_transform.radius)
            return;

        double fadingFactor = 1.0f - (dstHitToSource / this->_transform.radius);

        lightDestination += this->color * fadingFactor * this->intensity;
        lightCount++;
    }
}

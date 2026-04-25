/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "ray.hpp"

namespace RayTracer {
    Ray::Ray()
    {
        this->origin = Vector3();
        this->direction = Vector3();
    }

    Ray::Ray(Vector3 &_origin, Vector3 &_direction)
        : origin(_origin), direction(_direction)
    {
        // ...
    }

    Vector3 Ray::at(double t)
    {
        return this->origin + (this->direction * t);
    }
}

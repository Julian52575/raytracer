/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "rectangle3d.hpp"

namespace RayTracer {
    Rectangle3d::Rectangle3d()
    {
        // ...
    }

    Rectangle3d::Rectangle3d(Vector3 &_origin, Vector3 &_leftSide, Vector3 &_bottomSide)
        : origin(_origin), leftSide(_leftSide), bottomSide(_bottomSide)
    {
        // ...
    }

    Vector3 Rectangle3d::pointAt(double u, double v)
    {
        return origin + bottomSide * u + leftSide * v;
    }

    float Rectangle3d::aspectRatio()
    {
        return this->bottomSide.length() / this->leftSide.length();
    }
}

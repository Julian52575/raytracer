/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../vector3/vector3.hpp"

namespace RayTracer {
    class Rectangle3d {
        public:
            Rectangle3d();
            Rectangle3d(Vector3 &_origin, Vector3 &_leftSide, Vector3 &_bottomSide);
            ~Rectangle3d() = default;

        public:
            Vector3 pointAt(double u, double v);
            float aspectRatio();

        public:
            Vector3 origin;
            Vector3 leftSide;
            Vector3 bottomSide;
    };
}

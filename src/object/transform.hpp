/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../vector3/vector3.hpp"

namespace RayTracer {
/**
* @ingroup Renderable_Objects
* @brief Manage object transformation like translation, rotation.
* @class Transform.
*/
    class Transform {
        public:
            Transform();
            Transform(Vector3 &_position, Vector3 &_scale, Vector3 &_rotation, double _radius);
            ~Transform() = default;

        public:
            void translate(Vector3 &offset);
            void rotate(Vector3 &offset);
            void setPosition(Vector3 &position);
            void setRotation(Vector3 &rotation);
            void setScale(Vector3 &scale);
            void setRadius(double radius);

        public:
            Vector3 position;
            Vector3 scale;
            Vector3 rotation;
            double radius;
    };
}

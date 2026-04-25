/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "transform.hpp"

namespace RayTracer {
    Transform::Transform()
    {
        this->position = Vector3();
        this->rotation = Vector3();
        this->scale = Vector3(1, 1, 1);
        this->radius = 0;
    }

    Transform::Transform(Vector3 &_position, Vector3 &_scale, Vector3 &_rotation, double _radius)
        : position(_position), scale(_scale), rotation(_rotation), radius(_radius)
    {
        // ...
    }

    void Transform::translate(Vector3 &offset)
    {
        this->position += offset;
    }

    void Transform::rotate(Vector3 &offset)
    {
        this->rotation += offset;
    }

    void Transform::setPosition(Vector3 &position)
    {
        this->position = position;
    }

    void Transform::setRotation(Vector3 &rotation)
    {
        this->rotation = rotation;
    }

    void Transform::setScale(Vector3 &scale)
    {
        this->scale = scale;
    }

    void Transform::setRadius(double radius)
    {
        this->radius = radius;
    }
}

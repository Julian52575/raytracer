/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "AObject.hpp"

namespace RayTracer {
    AObject::AObject()
    {
        this->_transform = Transform();
    }

    AObject::AObject(Transform &transform)
    {
        this->_transform = transform;
    }

    Transform &AObject::getTransform()
    {
        return this->_transform;
    }
}

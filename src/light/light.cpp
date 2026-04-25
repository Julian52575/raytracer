/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "ALight.hpp"

namespace RayTracer {
    ALight::ALight()
    {
        this->_transform = Transform();
    }

    ALight::ALight(Transform &transform)
    {
        this->_transform = transform;
    }

    Transform &ALight::getTransform()
    {
        return this->_transform;
    }
}

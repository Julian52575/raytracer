/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "AMaterial.hpp"

namespace RayTracer {
    AMaterial::AMaterial()
    {
        this->emissionColor = Color(0, 0, 0);
        this->emissionIntensity = 0.0f;
    }

    void AMaterial::setEmission(Color &color, double intensity)
    {
        this->emissionColor = color;
        this->emissionIntensity = intensity;
    }

    Color AMaterial::getEmissionColor() const
    {
        return this->emissionColor;
    }

    double AMaterial::getEmissionIntensity() const
    {
        return this->emissionIntensity;
    }
}

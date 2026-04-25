/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "IMaterial.hpp"

namespace RayTracer {
/**
 * @brief Abstract class for material like RayTracer::Dielectric.
 * @class AMaterial.
* @ingroup Objects_Material
 */
    class AMaterial: public IMaterial {
        public:
            AMaterial();
            ~AMaterial() = default;

        public:
            void setEmission(Color &color, double intensity);
            Color getEmissionColor() const override;
            double getEmissionIntensity() const override;

        public:
            Color emissionColor;
            double emissionIntensity;
    };
}

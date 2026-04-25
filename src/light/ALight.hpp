/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "ILight.hpp"

namespace RayTracer {
    class ALight: public ILight {
        public:
            ALight();
            ALight(Transform &transform);
            ~ALight() = default;

        public:
            Transform &getTransform();

        protected:
            Transform _transform;
    };
}

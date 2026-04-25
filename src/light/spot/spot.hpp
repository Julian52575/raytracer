/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../ALight.hpp"

namespace RayTracer {
    class SpotLight: public ALight {
        public:
            SpotLight();
            SpotLight(double intensity, double radius, Vector3 position, Color color);
            ~SpotLight() = default;

        public:
            void gatherLight(Ray &ray, double maxDistance, Color &lightDestination, int &lightCount, HitRecord &record);

        public:
            double intensity;
            Transform transform;
            Color color;
    };
}

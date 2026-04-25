/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../ALight.hpp"

namespace RayTracer {
    class DirectionalLight: public ALight {
        public:
            DirectionalLight();
            DirectionalLight(Color _color, Vector3 _direction, double _intensity);
            ~DirectionalLight() = default;

        public:
            void gatherLight(Ray &ray, double maxDistance, Color &lightDestination, int &lightCount, HitRecord &record);

        public:
            Color color;
            Vector3 direction;
            double intensity;
    };
}

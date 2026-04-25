/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include <limits>

namespace RayTracer {
    class Interval {
        public:
            Interval();
            Interval(double _min, double _max);
            ~Interval() = default;

        public:
            double size() const;
            bool contains(double x) const;
            bool surrounds(double x) const;
            double clamp(double x) const;

        public:
            double min;
            double max;
    };
}

/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "random.hpp"

namespace RayTracer {
    double randomDouble()
    {
        return rand() / (RAND_MAX + 1.0f);
    }

    double randomDouble(double min, double max)
    {
        return min + (max - min) * randomDouble();
    }
}
